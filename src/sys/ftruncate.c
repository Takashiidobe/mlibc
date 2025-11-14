#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int ftruncate(int fd, off_t length) {
  long ret = __mlibc_syscall2(__NR_ftruncate, fd, (long)length);
  return (int)__mlibc_syscall_ret(ret);
}
