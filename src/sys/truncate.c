#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int truncate(const char *path, off_t length) {
  long ret = __mlibc_syscall2(__NR_truncate, (long)path, (long)length);
  return (int)__mlibc_syscall_ret(ret);
}
