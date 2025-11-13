#include <mlibc/sys.h>
#include <sys/wait.h>
#include <unistd.h>

/* Ensures __mlibc_exit() terminates the child with the provided status. */
int main(void) {
  pid_t pid = fork();
  if (pid < 0) {
    return 1;
  }

  if (pid == 0) {
    __mlibc_exit(55);
  }

  int status = 0;
  if (wait4(pid, &status, 0, NULL) < 0) {
    return 1;
  }
  if (!WIFEXITED(status)) {
    return 1;
  }
  if (WEXITSTATUS(status) != 55) {
    return 1;
  }

  return 0;
}
