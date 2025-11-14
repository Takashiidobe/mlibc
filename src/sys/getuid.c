#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

uid_t getuid(void) {
  long ret = __mlibc_syscall1(__NR_getuid, 0);
  if (ret < 0) {
    __mlibc_syscall_ret(ret);
    return (uid_t)-1;
  }
  return (uid_t)ret;
}
