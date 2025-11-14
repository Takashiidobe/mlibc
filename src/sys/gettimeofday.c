#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/time.h>

int gettimeofday(struct timeval *tv, struct timezone *tz) {
  long ret = __mlibc_syscall2(__NR_gettimeofday, (long)tv, (long)tz);
  return (int)__mlibc_syscall_ret(ret);
}
