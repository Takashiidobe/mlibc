#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int execve(const char *pathname, char *const argv[], char *const envp[]) {
  long ret =
      __mlibc_syscall3(__NR_execve, (long)pathname, (long)argv, (long)envp);
  return (int)__mlibc_syscall_ret(ret);
}
