#include <unistd.h>
#include <mlibc/sys.h>

#define __NR_close 6

int close(int fd) {
    return (int)__mlibc_syscall1(__NR_close, fd);
}
