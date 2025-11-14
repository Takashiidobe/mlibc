#include <fcntl.h>
#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <stdarg.h>

int open(const char *pathname, int flags, ...) {
  mode_t mode = 0;
  va_list ap;

  va_start(ap, flags);
  if (flags & O_CREAT) {
    mode = va_arg(ap, mode_t);
  }
  va_end(ap);

  long ret = __mlibc_syscall3(__NR_open, (long)pathname, flags, mode);
  return (int)__mlibc_syscall_ret(ret);
}
