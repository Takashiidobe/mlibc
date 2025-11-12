#include <unistd.h>
#include <mlibc/sys.h>

#define __NR_read 3

ssize_t read(int fd, void *buf, size_t count) {
    return (ssize_t)__mlibc_syscall3(__NR_read, fd, (long)buf, count);
}
