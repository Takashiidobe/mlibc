#include <errno.h>
#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

char *getcwd(char *buf, size_t size) {
  if (!buf || size == 0) {
    errno = EINVAL;
    return NULL;
  }

  long ret = __mlibc_syscall2(__NR_getcwd, (long)buf, size);
  if (ret < 0) {
    __mlibc_syscall_ret(ret);
    return NULL;
  }
  return buf;
}
