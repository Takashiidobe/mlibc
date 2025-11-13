#include <mlibc/sys.h>
#include <stdarg.h>
#include <sys/ioctl.h>

#define __NR_ioctl 54

int ioctl(int fd, unsigned long request, ...) {
  va_list ap;
  unsigned long arg = 0;

  va_start(ap, request);
  arg = va_arg(ap, unsigned long);
  va_end(ap);

  return (int)__mlibc_syscall3(__NR_ioctl, fd, request, arg);
}

