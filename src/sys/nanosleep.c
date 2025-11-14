#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <time.h>

int nanosleep(const struct timespec *req, struct timespec *rem) {
  long ret = __mlibc_syscall2(__NR_nanosleep, (long)req, (long)rem);
  return (int)__mlibc_syscall_ret(ret);
}
