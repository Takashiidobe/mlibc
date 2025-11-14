#include <stddef.h>
#include <string.h>

/* Ensures memcpy copies the requested bytes and returns the destination. */
int main(void) {
    static const unsigned char src[] = {0x10, 0x20, 0x30, 0x40, 0x50};
    unsigned char dest[sizeof(src)] = {0};

    if (memcpy(dest, src, sizeof(src)) != dest) {
        return 1;
    }
    for (size_t i = 0; i < sizeof(src); ++i) {
        if (dest[i] != src[i]) {
            return 2;
        }
    }

    if (memcpy(dest, src, 0) != dest) {
        return 3;
    }
    for (size_t i = 0; i < sizeof(src); ++i) {
        if (dest[i] != src[i]) {
            return 4;
        }
    }

    return 0;
}
