#include <time.h>

/* Validates nanosleep accepts short sleeps and leaves rem untouched on success. */
int main(void) {
    struct timespec req = {0, 1000000}; /* 1 ms */
    struct timespec rem = {0, 0};
    int rc = nanosleep(&req, &rem);
    if (rc != 0) {
        return 1;
    }
    if (rem.tv_sec != 0 || rem.tv_nsec != 0) {
        return 2;
    }
    return 0;
}
