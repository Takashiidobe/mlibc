#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int link(const char *oldpath, const char *newpath) {
  long ret = __mlibc_syscall2(__NR_link, (long)oldpath, (long)newpath);
  return (int)__mlibc_syscall_ret(ret);
}
