#include <fcntl.h>
#include <unistd.h>

/* Validates symlink() creates a link and readlink() returns the target path. */
int main(void) {
    static const char target[] = "/tmp/mlibc-symlink-target";
    static const char linkpath[] = "/tmp/mlibc-symlink-link";
    char buf[sizeof(target)];
    int fd;

    unlink(target);
    unlink(linkpath);

    fd = creat(target, 0600);
    if (fd < 0) {
        return 1;
    }
    close(fd);

    if (symlink(target, linkpath) != 0) {
        unlink(target);
        unlink(linkpath);
        return 2;
    }
    ssize_t len = readlink(linkpath, buf, sizeof(buf));
    if (len < 0 || (size_t)len != sizeof(target) - 1) {
        unlink(target);
        unlink(linkpath);
        return 3;
    }
    buf[len] = '\0';
    for (size_t i = 0; i < sizeof(target); ++i) {
        if (buf[i] != target[i]) {
            unlink(target);
            unlink(linkpath);
            return 4;
        }
    }

    unlink(target);
    unlink(linkpath);
    return 0;
}
