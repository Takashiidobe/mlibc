#include <stddef.h>
#include <unistd.h>

int main(void) {
    int fds[2];
    static const char message[] = "pipe-test";
    char buffer[sizeof(message)];

    if (pipe(fds) < 0) {
        return 1;
    }

    if (write(fds[1], message, sizeof(message)) != (ssize_t)sizeof(message)) {
        return 2;
    }

    if (close(fds[1]) < 0) {
        return 3;
    }

    if (read(fds[0], buffer, sizeof(buffer)) != (ssize_t)sizeof(buffer)) {
        return 4;
    }

    for (size_t i = 0; i < sizeof(message); ++i) {
        if (buffer[i] != message[i]) {
            return 5;
        }
    }

    if (close(fds[0]) < 0) {
        return 6;
    }

    return 0;
}
