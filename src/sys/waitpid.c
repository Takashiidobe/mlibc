#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

pid_t waitpid(pid_t pid, int *status, int options) {
  long ret = __mlibc_syscall3(__NR_waitpid, pid, (long)status, options);
  return (pid_t)__mlibc_syscall_ret(ret);
}
