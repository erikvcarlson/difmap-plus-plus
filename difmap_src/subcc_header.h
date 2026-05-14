#ifndef SUBCC_CUDA_H
#define SUBCC_CUDA_H

#ifdef HAVE_CUDA
int  subcc_cuda_available(void);
int  subcc_cuda(float *map_base, const float *beam_base,
                size_t map_bytes, size_t beam_bytes,
                size_t mptr_off, size_t bptr_off,
                int xwid, int ywid, int xskip, float cmpval);
void subcc_cuda_cleanup(void);
#else
static inline int  subcc_cuda_available(void) { return 0; }
static inline void subcc_cuda_cleanup(void)   {}
#endif

#endif