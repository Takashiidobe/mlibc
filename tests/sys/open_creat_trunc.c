#include <fcntl.h>
#include <stddef.h>
#include <unistd.h>

/* Ensures creat() makes a file, open() reads it back, and O_TRUNC truncates it. */
int main(void) {
    static const char path[] = "/tmp/mlibc-open-creat-test";
    static const char initial[] = "open-creat";
    static const char replacement[] = "truncated";
    char buffer[sizeof(replacement)];
    int fd;

    fd = creat(path, 0644);
    if (fd < 0) {
        return 1;
    }
    if (write(fd, initial, sizeof(initial) - 1) != (ssize_t)(sizeof(initial) - 1)) {
        close(fd);
        unlink(path);
        return 2;
    }
    if (close(fd) < 0) {
        unlink(path);
        return 3;
    }

    fd = open(path, O_RDONLY);
    if (fd < 0) {
        unlink(path);
        return 4;
    }
    if (read(fd, buffer, sizeof(initial) - 1) != (ssize_t)(sizeof(initial) - 1)) {
        close(fd);
        unlink(path);
        return 5;
    }
    if (close(fd) < 0) {
        unlink(path);
        return 6;
    }
    for (size_t i = 0; i < sizeof(initial) - 1; ++i) {
        if (buffer[i] != initial[i]) {
            unlink(path);
            return 7;
        }
    }

    fd = open(path, O_WRONLY | O_TRUNC);
    if (fd < 0) {
        unlink(path);
        return 8;
    }
    if (write(fd, replacement, sizeof(replacement) - 1) !=
        (ssize_t)(sizeof(replacement) - 1)) {
        close(fd);
        unlink(path);
        return 9;
    }
    if (close(fd) < 0) {
        unlink(path);
        return 10;
    }

    fd = open(path, O_RDONLY);
    if (fd < 0) {
        unlink(path);
        return 11;
    }
    if (read(fd, buffer, sizeof(replacement) - 1) !=
        (ssize_t)(sizeof(replacement) - 1)) {
        close(fd);
        unlink(path);
        return 12;
    }
    if (close(fd) < 0) {
        unlink(path);
        return 13;
    }
    for (size_t i = 0; i < sizeof(replacement) - 1; ++i) {
        if (buffer[i] != replacement[i]) {
            unlink(path);
            return 14;
        }
    }

    if (unlink(path) < 0) {
        return 15;
    }

    return 0;
}
