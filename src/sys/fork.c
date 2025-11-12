#include <unistd.h>
#include <mlibc/sys.h>

#define __NR_fork 2

pid_t fork(void) {
    return (pid_t)__mlibc_syscall1(__NR_fork, 0);
}
