#include <errno.h>
#include <signal.h>
#include <unistd.h>

/* Verifies kill rejects invalid signal numbers with EINVAL. */
int main(void) {
    errno = 0;

    if (kill(getpid(), 999) != -1) {
        return 1;
    }
    if (errno != EINVAL) {
        return 2;
    }

    return 0;
}
