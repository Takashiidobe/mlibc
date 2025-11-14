#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

/* Verifies open() fails with ENOENT when the file does not exist. */
int main(void) {
    static const char path[] = "/tmp/mlibc-open-errno-test";

    unlink(path);

    errno = 0;
    if (open(path, O_RDONLY) != -1) {
        return 1;
    }
    if (errno != ENOENT) {
        return 2;
    }

    return 0;
}
