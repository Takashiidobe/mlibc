#include "mlibc/sys.h"

#define __MLIBC_NR_exit 1

__attribute__((noreturn))
void __mlibc_exit(int status) {
    __mlibc_syscall1(__MLIBC_NR_exit, status);
    __builtin_unreachable();
}
