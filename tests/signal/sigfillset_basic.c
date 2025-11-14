#include <signal.h>

/* Verifies sigfillset marks representative signals as present. */
int main(void) {
    sigset_t set;

    if (sigfillset(&set) != 0) {
        return 1;
    }
    if (sigismember(&set, SIGUSR1) != 1) {
        return 2;
    }
    if (sigismember(&set, SIGCHLD) != 1) {
        return 3;
    }

    return 0;
}
