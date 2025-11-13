#include <stddef.h>
#include <unistd.h>

/* Ensures data written to one end of a pipe is read back unchanged. */
int main(void) {
    int fds[2];
    static const char message[] = "pipe-test";
    char buffer[sizeof(message)];

    int pipe_rc = pipe(fds);
    if (pipe_rc < 0) {
        return pipe_rc;
    }

    if (write(fds[1], message, sizeof(message)) != (ssize_t)sizeof(message)) {
        close(fds[0]);
        close(fds[1]);
        return 2;
    }

    int close_rc = close(fds[1]);
    if (close_rc < 0) {
        close(fds[0]);
        return close_rc;
    }

    if (read(fds[0], buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
        close(fds[0]);
        return 4;
    }

    for (size_t i = 0; i < sizeof(message); ++i) {
        if (buffer[i] != message[i]) {
            close(fds[0]);
            return 5;
        }
    }

    close_rc = close(fds[0]);
    return close_rc;
}
