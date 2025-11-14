#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

ssize_t write(int fd, const void *buf, size_t count) {
  long ret = __mlibc_syscall3(__NR_write, fd, (long)buf, count);
  return (ssize_t)__mlibc_syscall_ret(ret);
}
