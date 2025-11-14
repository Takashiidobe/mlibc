#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Ensures stat/fstat report size and file type accurately. */
int main(void) {
    static const char path[] = "/tmp/mlibc-stat-file";
    int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        return 1;
    }

    static const char payload[] = "abc";
    if (write(fd, payload, sizeof(payload)) != (ssize_t)sizeof(payload)) {
        close(fd);
        unlink(path);
        return 2;
    }

    struct stat sb;
    if (stat(path, &sb) != 0) {
        close(fd);
        unlink(path);
        return 3;
    }
    if (!S_ISREG(sb.st_mode)) {
        close(fd);
        unlink(path);
        return 4;
    }
    if (sb.st_size != (off_t)sizeof(payload)) {
        close(fd);
        unlink(path);
        return 5;
    }

    if (fstat(fd, &sb) != 0) {
        close(fd);
        unlink(path);
        return 5;
    }
    if (sb.st_size != (off_t)sizeof(payload)) {
        close(fd);
        unlink(path);
        return 6;
    }

    close(fd);
    unlink(path);
    return 0;
}
