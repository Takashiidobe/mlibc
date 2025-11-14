#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

pid_t getpid(void) {
  long ret = __mlibc_syscall1(__NR_getpid, 0);
  return (pid_t)__mlibc_syscall_ret(ret);
}
