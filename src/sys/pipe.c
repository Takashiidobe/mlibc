#include <mlibc/sys.h>
#include <unistd.h>

#define __NR_pipe 42

int pipe(int fds[2]) { return (int)__mlibc_syscall1(__NR_pipe, (long)fds); }
