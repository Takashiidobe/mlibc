#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/stat.h>

int mkdir(const char *path, mode_t mode) {
  long ret = __mlibc_syscall2(__NR_mkdir, (long)path, mode);
  return (int)__mlibc_syscall_ret(ret);
}
