#include <sys/ioctl.h>
#include <unistd.h>

/* Checks that FIONREAD reports the exact number of queued pipe bytes. */
int main(void) {
    int fds[2];
    static const char payload[] = "ioctl-payload";
    int available = 0;

    int pipe_rc = pipe(fds);
    if (pipe_rc < 0) {
        return pipe_rc;
    }

    if (write(fds[1], payload, sizeof(payload)) != (ssize_t)sizeof(payload)) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    if (ioctl(fds[0], FIONREAD, &available) < 0) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }
    if (available != (int)sizeof(payload)) {
        close(fds[0]);
        close(fds[1]);
        return 1;
    }

    char buffer[sizeof(payload)];
    if (read(fds[0], buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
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
