#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/wait.h>

pid_t wait4(pid_t pid, int *status, int options, struct rusage *rusage) {
  long ret =
      __mlibc_syscall4(__NR_wait4, pid, (long)status, options, (long)rusage);
  return (pid_t)__mlibc_syscall_ret(ret);
}
