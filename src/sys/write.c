#include <unistd.h>
#include <mlibc/sys.h>

#define __NR_write 4

ssize_t write(int fd, const void *buf, size_t count) {
    return (ssize_t)__mlibc_syscall3(__NR_write, fd, (long)buf, count);
}
