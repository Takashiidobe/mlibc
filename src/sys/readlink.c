#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

ssize_t readlink(const char *restrict path, char *restrict buf, size_t bufsiz) {
  long ret = __mlibc_syscall3(__NR_readlink, (long)path, (long)buf, bufsiz);
  return (ssize_t)__mlibc_syscall_ret(ret);
}
