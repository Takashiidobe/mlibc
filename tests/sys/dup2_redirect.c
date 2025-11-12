#include <stddef.h>
#include <unistd.h>

int main(void) {
    int fds[2];
    if (pipe(fds) < 0) {
        return 1;
    }

    int target_fd = 7;
    close(target_fd);

    if (dup2(fds[0], target_fd) != target_fd) {
        return 2;
    }

    if (close(fds[0]) < 0) {
        return 3;
    }

    static const char payload[] = "dup2-check";
    if (write(fds[1], payload, sizeof(payload)) != (ssize_t)sizeof(payload)) {
        return 4;
    }
    if (close(fds[1]) < 0) {
        return 5;
    }

    char buffer[sizeof(payload)];
    if (read(target_fd, buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
        return 6;
    }
    if (close(target_fd) < 0) {
        return 7;
    }

    for (size_t i = 0; i < sizeof(payload); ++i) {
        if (buffer[i] != payload[i]) {
            return 8;
        }
    }

    return 0;
}
