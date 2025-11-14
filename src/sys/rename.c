#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int rename(const char *oldpath, const char *newpath) {
  long ret = __mlibc_syscall2(__NR_rename, (long)oldpath, (long)newpath);
  return (int)__mlibc_syscall_ret(ret);
}
