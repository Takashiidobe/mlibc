#include <fcntl.h>
#include <stddef.h>
#include <sys/types.h>
#include <unistd.h>

/* Validates lseek repositions the file offset before writing. */
int main(void) {
    static const char path[] = "/tmp/mlibc-lseek-test";
    int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        return 1;
    }

    static const char payload[] = "abcdef";
    if (write(fd, payload, sizeof(payload) - 1) != (ssize_t)(sizeof(payload) - 1)) {
        close(fd);
        unlink(path);
        return 2;
    }

    if (lseek(fd, 2, SEEK_SET) != 2) {
        close(fd);
        unlink(path);
        return 3;
    }
    static const char overwrite[] = "ZZ";
    if (write(fd, overwrite, sizeof(overwrite) - 1) != (ssize_t)(sizeof(overwrite) - 1)) {
        close(fd);
        unlink(path);
        return 4;
    }

    if (lseek(fd, 0, SEEK_SET) != 0) {
        close(fd);
        unlink(path);
        return 5;
    }

    char buffer[sizeof(payload) - 1];
    if (read(fd, buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
        close(fd);
        unlink(path);
        return 6;
    }

    close(fd);
    unlink(path);

    static const char expected[] = {'a', 'b', 'Z', 'Z', 'e', 'f'};
    for (size_t i = 0; i < sizeof(expected); ++i) {
        if (buffer[i] != expected[i]) {
            return 7;
        }
    }

    return 0;
}
