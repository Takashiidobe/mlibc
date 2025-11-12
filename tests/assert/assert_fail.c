#include <assert.h>
#include <mlibc/sys.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        return 1;
    }

    if (pid == 0) {
        assert(0);
        __builtin_trap();
    }

    int status = 0;
    if (wait4(pid, &status, 0, NULL) < 0) {
        return 2;
    }
    if (!WIFEXITED(status)) {
        return 3;
    }
    if (WEXITSTATUS(status) != 134) {
        return 4;
    }

    return 0;
}
