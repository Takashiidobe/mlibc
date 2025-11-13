#include <fcntl.h>
#include <unistd.h>

/* Verifies F_SETFL adds O_NONBLOCK to the descriptor status flags. */
int main(void) {
    int fds[2];
    int pipe_rc = pipe(fds);
    if (pipe_rc < 0) {
        return pipe_rc;
    }

    int status_flags = fcntl(fds[0], F_GETFL);
    if (status_flags < 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    if (fcntl(fds[0], F_SETFL, status_flags | O_NONBLOCK) < 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    status_flags = fcntl(fds[0], F_GETFL);
    if ((status_flags & O_NONBLOCK) == 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    int close_rc = close(fds[0]);
    if (close_rc < 0) {
        close(fds[1]);
        return close_rc;
    }
    close_rc = close(fds[1]);
    return close_rc;
}
