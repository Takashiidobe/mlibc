#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

pid_t fork(void) {
  long ret = __mlibc_syscall1(__NR_fork, 0);
  return (pid_t)__mlibc_syscall_ret(ret);
}
