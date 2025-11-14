#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int dup(int oldfd) {
  long ret = __mlibc_syscall1(__NR_dup, oldfd);
  return (int)__mlibc_syscall_ret(ret);
}
