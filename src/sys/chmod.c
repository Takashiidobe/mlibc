#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/stat.h>

int chmod(const char *pathname, mode_t mode) {
  long ret = __mlibc_syscall2(__NR_chmod, (long)pathname, mode);
  return (int)__mlibc_syscall_ret(ret);
}
