#include <mlibc/sys.h>
#include <sys/wait.h>
#include <unistd.h>

/* Ensures waitpid reaps a specific child and reports its status. */
int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        return 1;
    }

    if (pid == 0) {
        __mlibc_exit(42);
    }

    int status = 0;
    pid_t got = waitpid(pid, &status, 0);
    if (got != pid) {
        return 2;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 42) {
        return 3;
    }
    return 0;
}
