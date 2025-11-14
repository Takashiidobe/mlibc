#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

pid_t getppid(void) {
  long ret = __mlibc_syscall1(__NR_getppid, 0);
  return (pid_t)__mlibc_syscall_ret(ret);
}
