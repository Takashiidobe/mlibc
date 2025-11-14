#include <fcntl.h>
#include <unistd.h>

/* Ensures rename() moves the file and retains its content. */
int main(void) {
    static const char src[] = "/tmp/mlibc-rename-src";
    static const char dst[] = "/tmp/mlibc-rename-dst";
    char c;
    int fd;

    unlink(src);
    unlink(dst);
    fd = creat(src, 0600);
    if (fd < 0) {
        return 1;
    }
    if (write(fd, "r", 1) != 1) {
        close(fd);
        unlink(src);
        return 2;
    }
    close(fd);

    if (rename(src, dst) != 0) {
        unlink(src);
        unlink(dst);
        return 3;
    }
    fd = open(dst, O_RDONLY);
    if (fd < 0) {
        unlink(dst);
        return 4;
    }
    if (read(fd, &c, 1) != 1 || c != 'r') {
        close(fd);
        unlink(dst);
        return 5;
    }
    close(fd);
    if (unlink(dst) != 0) {
        return 6;
    }
    return 0;
}
