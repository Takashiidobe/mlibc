#include <fcntl.h>
#include <unistd.h>

/* Ensures link() creates a second name that remains after removing the first. */
int main(void) {
    static const char src[] = "/tmp/mlibc-link-src";
    static const char dst[] = "/tmp/mlibc-link-dst";
    char ch;
    int fd;

    unlink(src);
    unlink(dst);
    fd = creat(src, 0600);
    if (fd < 0) {
        return 1;
    }
    if (write(fd, "x", 1) != 1) {
        close(fd);
        unlink(src);
        return 2;
    }
    close(fd);

    if (link(src, dst) != 0) {
        unlink(src);
        return 3;
    }
    if (unlink(src) != 0) {
        unlink(dst);
        return 4;
    }
    fd = open(dst, O_RDONLY);
    if (fd < 0) {
        unlink(dst);
        return 5;
    }
    if (read(fd, &ch, 1) != 1 || ch != 'x') {
        close(fd);
        unlink(dst);
        return 6;
    }
    close(fd);
    if (unlink(dst) != 0) {
        return 7;
    }
    return 0;
}
