#include <stddef.h>
#include <sys/time.h>

/* Ensures gettimeofday returns success and a non-negative timestamp. */
int main(void) {
    struct timeval tv;
    if (gettimeofday(&tv, NULL) != 0) {
        return 1;
    }
    if (tv.tv_sec < 0 || tv.tv_usec < 0) {
        return 2;
    }
    return 0;
}
