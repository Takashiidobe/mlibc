#include <stddef.h>
#include <unistd.h>

/* Ensures getcwd() returns an absolute path reflecting the current directory. */
int main(void) {
    char buf[256];

    if (chdir("/") != 0) {
        return 1;
    }
    if (getcwd(buf, sizeof(buf)) != buf) {
        return 2;
    }
    if (buf[0] != '/' || buf[1] != '\0') {
        return 3;
    }

    return 0;
}
