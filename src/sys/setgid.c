#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

int setgid(gid_t gid) {
  long ret = __mlibc_syscall1(__NR_setgid, gid);
  return (int)__mlibc_syscall_ret(ret);
}
