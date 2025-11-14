#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t saw_signal = 0;

static void handler(int sig) {
    (void)sig;
    saw_signal = 1;
}

/* Ensures sigaction installs handlers and receives signals. */
int main(void) {
    struct sigaction action = {0}, old_action;
    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGUSR1, &action, &old_action) != 0) {
        return 1;
    }
    if (kill(getpid(), SIGUSR1) != 0) {
        return 2;
    }
    if (!saw_signal) {
        return 3;
    }
    if (sigaction(SIGUSR1, &old_action, NULL) != 0) {
        return 4;
    }
    return 0;
}
