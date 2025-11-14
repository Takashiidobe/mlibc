#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <signal.h>

int kill(pid_t pid, int sig) {
  long ret = __mlibc_syscall2(__NR_kill, pid, sig);
  return (int)__mlibc_syscall_ret(ret);
}
