#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/stat.h>

#include "stat_internal.h"

int fstat(int fd, struct stat *buf) {
  struct __mlibc_kernel_stat64 ksb;
  long ret = __mlibc_syscall2(__NR_fstat64, fd, (long)&ksb);
  if (ret == 0) {
    __mlibc_convert_stat(buf, &ksb);
  }
  return (int)__mlibc_syscall_ret(ret);
}
