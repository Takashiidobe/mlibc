#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int access(const char *pathname, int mode) {
  long ret = __mlibc_syscall2(__NR_access, (long)pathname, mode);
  return (int)__mlibc_syscall_ret(ret);
}
