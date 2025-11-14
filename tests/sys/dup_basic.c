#include <unistd.h>

/* Ensures dup() duplicates a file descriptor and the duplicate is functional. */
int main(void) {
    int fds[2];
    char buffer[2];

    if (pipe(fds) != 0) {
        return 1;
    }

    int dupfd = dup(fds[1]);
    if (dupfd < 0) {
        close(fds[0]);
        close(fds[1]);
        return 2;
    }

    if (write(dupfd, "ok", 2) != 2) {
        close(fds[0]);
        close(fds[1]);
        close(dupfd);
        return 3;
    }
    close(dupfd);
    close(fds[1]);

    if (read(fds[0], buffer, 2) != 2) {
        close(fds[0]);
        return 4;
    }
    close(fds[0]);

    if (buffer[0] != 'o' || buffer[1] != 'k') {
        return 5;
    }

    return 0;
}
