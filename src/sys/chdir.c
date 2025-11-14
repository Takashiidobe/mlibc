#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int chdir(const char *path) {
  long ret = __mlibc_syscall1(__NR_chdir, (long)path);
  return (int)__mlibc_syscall_ret(ret);
}
