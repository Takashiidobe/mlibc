#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Checks ftruncate()/truncate() shrink a file to the requested sizes. */
int main(void) {
    static const char path[] = "/tmp/mlibc-ftruncate-test";
    int fd;
    struct stat sb;

    unlink(path);
    fd = creat(path, 0600);
    if (fd < 0) {
        return 1;
    }
    if (write(fd, "data", 4) != 4) {
        close(fd);
        unlink(path);
        return 2;
    }
    if (ftruncate(fd, 2) != 0) {
        close(fd);
        unlink(path);
        return 3;
    }
    if (close(fd) != 0) {
        unlink(path);
        return 4;
    }
    if (stat(path, &sb) != 0 || sb.st_size != 2) {
        unlink(path);
        return 5;
    }
    if (truncate(path, 1) != 0) {
        unlink(path);
        return 6;
    }
    if (stat(path, &sb) != 0 || sb.st_size != 1) {
        unlink(path);
        return 7;
    }
    if (unlink(path) != 0) {
        return 8;
    }

    return 0;
}
