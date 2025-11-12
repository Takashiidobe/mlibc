#include <sys/wait.h>
#include <mlibc/sys.h>

#define __NR_wait4 114

pid_t wait4(pid_t pid, int *status, int options, struct rusage *rusage) {
    return (pid_t)__mlibc_syscall4(__NR_wait4, pid, (long)status, options, (long)rusage);
}
