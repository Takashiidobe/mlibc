#include <assert.h>
#include <sys/wait.h>
#include <unistd.h>

/* Verifies that a failed assert aborts the child with the expected status. */
int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        return 1;
    }

    if (pid == 0) {
        assert(0);
        __builtin_unreachable();
    }

    int status = 0;
    if (wait4(pid, &status, 0, NULL) < 0) {
        return 1;
    }
    if (!WIFEXITED(status)) {
        return 1;
    }
    if (WEXITSTATUS(status) != 134) {
        return 1;
    }

    return 0;
}
