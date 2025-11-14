#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int rmdir(const char *pathname) {
  long ret = __mlibc_syscall1(__NR_rmdir, (long)pathname);
  return (int)__mlibc_syscall_ret(ret);
}
