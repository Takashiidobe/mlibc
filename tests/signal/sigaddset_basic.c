#include <errno.h>
#include <signal.h>

/* Checks sigaddset/sigdelset toggle membership and validate inputs. */
int main(void) {
    sigset_t set;

    if (sigemptyset(&set) != 0) {
        return 1;
    }
    if (sigaddset(&set, SIGUSR2) != 0) {
        return 2;
    }
    if (sigismember(&set, SIGUSR2) != 1) {
        return 3;
    }
    if (sigdelset(&set, SIGUSR2) != 0) {
        return 4;
    }
    if (sigismember(&set, SIGUSR2) != 0) {
        return 5;
    }

    errno = 0;
    if (sigaddset(&set, 0) != -1 || errno != EINVAL) {
        return 6;
    }

    return 0;
}
