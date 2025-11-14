#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <unistd.h>

int pipe(int fds[2]) {
  long ret = __mlibc_syscall1(__NR_pipe, (long)fds);
  return (int)__mlibc_syscall_ret(ret);
}
