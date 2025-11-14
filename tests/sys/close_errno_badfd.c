#include <errno.h>
#include <unistd.h>

/* Ensures close(-1) reports EBADF and returns -1. */
int main(void) {
    errno = 0;

    if (close(-1) != -1) {
        return 1;
    }
    if (errno != EBADF) {
        return 2;
    }

    return 0;
}
