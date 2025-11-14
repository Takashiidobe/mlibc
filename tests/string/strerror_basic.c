#include <errno.h>
#include <string.h>

/* Validates strerror returns canonical descriptions and handles unknown codes. */
int main(void) {
    if (strcmp(strerror(ENOENT), "No such file or directory") != 0) {
        return 1;
    }
    if (strcmp(strerror(EINVAL), "Invalid argument") != 0) {
        return 2;
    }
    if (strcmp(strerror(9999), "Unknown error") != 0) {
        return 3;
    }
    return 0;
}
