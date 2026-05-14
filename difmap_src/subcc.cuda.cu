#include <cuda_runtime.h>
#include <stdio.h>

/*
 * CUDA kernel: subtract scaled beam from map over the CLEAN area.
 * Each thread handles one pixel in the (xwid x ywid) region.
 */
__global__ static void subcc_kernel(float *map, const float *beam,
                                     int xwid, int ywid,
                                     int xskip, float cmpval)
{
  int ix = blockIdx.x * blockDim.x + threadIdx.x;
  int iy = blockIdx.y * blockDim.y + threadIdx.y;
  if(ix < xwid && iy < ywid) {
    int offset = iy * xskip + ix;
    map[offset] -= beam[offset] * cmpval;
  }
}

/*
 * State for the persistent GPU buffers.
 * Allocated once on first call, reused on subsequent calls.
 */
static float *d_map  = NULL;
static float *d_beam = NULL;
static size_t d_map_bytes  = 0;
static size_t d_beam_bytes = 0;
static int    cuda_ok = -1; /* -1=untested, 0=unavailable, 1=available */

/*
 * Check whether a CUDA device is available. Called once.
 */
int subcc_cuda_available(void)
{
  if(cuda_ok >= 0)
    return cuda_ok;
  int ndev = 0;
  cudaError_t err = cudaGetDeviceCount(&ndev);
  cuda_ok = (err == cudaSuccess && ndev > 0) ? 1 : 0;
  if(cuda_ok)
    fprintf(stdout, "subcc: CUDA device available - using GPU path.\n");
  else
    fprintf(stdout, "subcc: No CUDA device - using CPU path.\n");
  return cuda_ok;
}

/*
 * Upload map and beam to GPU if not already there, or if size changed.
 */
static int ensure_gpu_buffers(float *map, const float *beam,
                               size_t map_bytes, size_t beam_bytes)
{
  if(map_bytes != d_map_bytes) {
    if(d_map) cudaFree(d_map);
    if(cudaMalloc(&d_map, map_bytes) != cudaSuccess) {
      d_map = NULL; d_map_bytes = 0;
      return 0;
    }
    d_map_bytes = map_bytes;
  }
  if(beam_bytes != d_beam_bytes) {
    if(d_beam) cudaFree(d_beam);
    if(cudaMalloc(&d_beam, beam_bytes) != cudaSuccess) {
      d_beam = NULL; d_beam_bytes = 0;
      return 0;
    }
    d_beam_bytes = beam_bytes;
  }
  return 1;
}

/*
 * Perform the subcc operation on the GPU.
 *
 * map_base  - pointer to element [0,0] of the full map array (host)
 * beam_base - pointer to element [0,0] of the full beam array (host)
 * map_bytes - total size of the map array in bytes
 * beam_bytes- total size of the beam array in bytes
 * mptr_off  - byte offset of the CLEAN area corner in map
 * bptr_off  - byte offset of the corresponding beam corner
 * xwid,ywid - dimensions of the CLEAN area
 * xskip     - map row stride in floats
 * cmpval    - the component value to subtract
 *
 * Returns 1 on success, 0 on failure (caller should fall back to CPU).
 */
int subcc_cuda(float *map_base, const float *beam_base,
               size_t map_bytes, size_t beam_bytes,
               size_t mptr_off, size_t bptr_off,
               int xwid, int ywid, int xskip, float cmpval)
{
  if(!ensure_gpu_buffers(map_base, beam_base, map_bytes, beam_bytes))
    return 0;

  /* Upload full arrays */
  if(cudaMemcpy(d_map,  map_base,  map_bytes,  cudaMemcpyHostToDevice) != cudaSuccess) return 0;
  if(cudaMemcpy(d_beam, beam_base, beam_bytes, cudaMemcpyHostToDevice) != cudaSuccess) return 0;

  /* Launch kernel over the CLEAN area only */
  float *d_mptr = (float*)((char*)d_map  + mptr_off);
  float *d_bptr = (float*)((char*)d_beam + bptr_off);

  dim3 block(16, 16);
  dim3 grid((xwid + 15) / 16, (ywid + 15) / 16);
  subcc_kernel<<<grid, block>>>(d_mptr, d_bptr, xwid, ywid, xskip, cmpval);

  if(cudaGetLastError() != cudaSuccess) return 0;

  /* Download updated map */
  if(cudaMemcpy(map_base, d_map, map_bytes, cudaMemcpyDeviceToHost) != cudaSuccess) return 0;

  return 1;
}

/*
 * Free persistent GPU buffers. Call this at program exit.
 */
void subcc_cuda_cleanup(void)
{
  if(d_map)  { cudaFree(d_map);  d_map  = NULL; d_map_bytes  = 0; }
  if(d_beam) { cudaFree(d_beam); d_beam = NULL; d_beam_bytes = 0; }
}