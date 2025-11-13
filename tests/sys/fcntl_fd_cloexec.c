#include <fcntl.h>
#include <unistd.h>

/* Ensures F_SETFD applies FD_CLOEXEC on a pipe read end. */
int main(void) {
    int fds[2];
    int pipe_rc = pipe(fds);
    if (pipe_rc < 0) {
        return pipe_rc;
    }

    int fd_flags = fcntl(fds[0], F_GETFD);
    if (fd_flags < 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }
    if (fd_flags != 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    if (fcntl(fds[0], F_SETFD, FD_CLOEXEC) < 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    fd_flags = fcntl(fds[0], F_GETFD);
    if (fd_flags != FD_CLOEXEC) {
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
