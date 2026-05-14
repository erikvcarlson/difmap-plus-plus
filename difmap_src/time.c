#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

double current_usec(void)
{
	struct timeval tv;
	gettimeofday(&tv,0);
	return((tv.tv_sec*1000000.0)+(tv.tv_usec));
}
