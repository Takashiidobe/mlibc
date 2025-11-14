#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int symlink(const char *target, const char *linkpath) {
  long ret = __mlibc_syscall2(__NR_symlink, (long)target, (long)linkpath);
  return (int)__mlibc_syscall_ret(ret);
}
