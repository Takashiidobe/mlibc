#include <sys/time.h>
#include <unistd.h>

/* Ensures sleep(1) delays at least ~0.5s and reports success. */
int main(void) {
    struct timeval before;
    struct timeval after;

    if (gettimeofday(&before, NULL) != 0) {
        return 1;
    }
    if (sleep(1) != 0) {
        return 2;
    }
    if (gettimeofday(&after, NULL) != 0) {
        return 3;
    }

    long long elapsed =
        (long long)(after.tv_sec - before.tv_sec) * 1000000LL + (after.tv_usec - before.tv_usec);
    if (elapsed < 500000) {
        return 4;
    }
    return 0;
}
