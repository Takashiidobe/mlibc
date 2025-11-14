#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

int setuid(uid_t uid) {
  long ret = __mlibc_syscall1(__NR_setuid, uid);
  return (int)__mlibc_syscall_ret(ret);
}
