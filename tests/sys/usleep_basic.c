#include <sys/time.h>
#include <unistd.h>

/* Ensures usleep waits for small intervals and returns success. */
int main(void) {
    struct timeval before;
    struct timeval after;

    if (gettimeofday(&before, NULL) != 0) {
        return 1;
    }
    if (usleep(20000) != 0) {
        return 2;
    }
    if (gettimeofday(&after, NULL) != 0) {
        return 3;
    }

    long long elapsed =
        (long long)(after.tv_sec - before.tv_sec) * 1000000LL + (after.tv_usec - before.tv_usec);
    if (elapsed < 10000) {
        return 4;
    }
    return 0;
}
