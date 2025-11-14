#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int unlink(const char *pathname) {
  long ret = __mlibc_syscall1(__NR_unlink, (long)pathname);
  return (int)__mlibc_syscall_ret(ret);
}
