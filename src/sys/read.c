#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

ssize_t read(int fd, void *buf, size_t count) {
  long ret = __mlibc_syscall3(__NR_read, fd, (long)buf, count);
  return (ssize_t)__mlibc_syscall_ret(ret);
}
