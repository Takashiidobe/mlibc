#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

gid_t getgid(void) {
  long ret = __mlibc_syscall1(__NR_getgid, 0);
  if (ret < 0) {
    __mlibc_syscall_ret(ret);
    return (gid_t)-1;
  }
  return (gid_t)ret;
}
