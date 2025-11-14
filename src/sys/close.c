#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int close(int fd) {
  long ret = __mlibc_syscall1(__NR_close, fd);
  return (int)__mlibc_syscall_ret(ret);
}
