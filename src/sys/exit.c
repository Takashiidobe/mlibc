#include "mlibc/sys.h"
#include <mlibc/syscall.h>

__attribute__((noreturn)) void __mlibc_exit(int status) {
  __mlibc_syscall1(__NR_exit, status);
  __builtin_unreachable();
}
