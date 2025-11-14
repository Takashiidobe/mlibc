#include <signal.h>

/* Ensures sigemptyset clears all signal bits. */
int main(void) {
    sigset_t set;

    if (sigemptyset(&set) != 0) {
        return 1;
    }
    if (sigismember(&set, SIGINT) != 0) {
        return 2;
    }
    if (sigismember(&set, SIGTERM) != 0) {
        return 3;
    }

    return 0;
}
