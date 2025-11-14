#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

mode_t umask(mode_t mask) {
  long ret = __mlibc_syscall1(__NR_umask, mask);
  if (ret < 0) {
    __mlibc_syscall_ret(ret);
    return (mode_t)-1;
  }
  return (mode_t)ret;
}
