#include <fcntl.h>
#include <mlibc/sys.h>
#include <stdarg.h>

#define __NR_fcntl 55

static int command_needs_arg(int cmd) {
  switch (cmd) {
  case F_GETFD:
  case F_GETFL:
  case F_GETOWN:
  case F_GETSIG:
  case F_GETLEASE:
  case F_GETPIPE_SZ:
  case F_GET_SEALS:
    return 0;
  default:
    return 1;
  }
}

int fcntl(int fd, int cmd, ...) {
  va_list ap;
  long arg = 0;

  va_start(ap, cmd);
  if (command_needs_arg(cmd)) {
    arg = va_arg(ap, long);
  }
  va_end(ap);

  return (int)__mlibc_syscall3(__NR_fcntl, fd, cmd, arg);
}

