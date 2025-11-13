#include <stddef.h>
#include <unistd.h>

/* Confirms dup2 reassigns a descriptor and the new handle receives pipe data. */
int main(void) {
    int fds[2];
    int pipe_rc = pipe(fds);
    if (pipe_rc < 0) {
        return pipe_rc;
    }

    static const int target_fd = 7;
    close(target_fd);

    if (dup2(fds[0], target_fd) != target_fd) {
        close(fds[0]);
        close(fds[1]);
        return 2;
    }

    int close_rc = close(fds[0]);
    if (close_rc < 0) {
        close(fds[1]);
        close(target_fd);
        return close_rc;
    }

    static const char payload[] = "dup2-check";
    if (write(fds[1], payload, sizeof(payload)) != (ssize_t)sizeof(payload)) {
        close(fds[1]);
        close(target_fd);
        return 4;
    }
    close_rc = close(fds[1]);
    if (close_rc < 0) {
        close(target_fd);
        return close_rc;
    }

    char buffer[sizeof(payload)];
    if (read(target_fd, buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
        close(target_fd);
        return 6;
    }

    close_rc = close(target_fd);
    if (close_rc < 0) {
        return close_rc;
    }

    for (size_t i = 0; i < sizeof(payload); ++i) {
        if (buffer[i] != payload[i]) {
            return 8;
        }
    }

    return 0;
}
