#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <signal.h>

int sigaction(int sig, const struct sigaction *restrict act,
              struct sigaction *restrict oldact) {
  long ret = __mlibc_syscall3(__NR_sigaction, sig, (long)act, (long)oldact);
  return (int)__mlibc_syscall_ret(ret);
}
