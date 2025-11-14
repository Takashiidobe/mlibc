#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Checks lstat() behaves like stat() for regular files. */
int main(void) {
    static const char path[] = "/tmp/mlibc-lstat-test";
    int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0600);
    if (fd < 0) {
        return 1;
    }
    if (write(fd, "x", 1) != 1) {
        close(fd);
        unlink(path);
        return 2;
    }

    struct stat sb;
    if (lstat(path, &sb) != 0) {
        close(fd);
        unlink(path);
        return 3;
    }
    if (!S_ISREG(sb.st_mode) || sb.st_size != 1) {
        close(fd);
        unlink(path);
        return 4;
    }

    close(fd);
    unlink(path);
    return 0;
}
