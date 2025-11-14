#include <signal.h>
#include <unistd.h>

/* Ensures kill(getpid(), 0) succeeds and leaves the process alive. */
int main(void) {
    if (kill(getpid(), 0) != 0) {
        return 1;
    }

    return 0;
}
