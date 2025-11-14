#include <stddef.h>
#include <string.h>

/* Ensures memccpy copies through the sentinel byte and returns the next pointer. */
int main(void) {
    unsigned char dest[8] = {0};
    static const unsigned char src[] = {0x11, 0x22, 0x33, 0x44};

    unsigned char *ret = memccpy(dest, src, 0x33, sizeof(src));
    if (!ret || ret != dest + 3) {
        return 1;
    }
    static const unsigned char expected[] = {0x11, 0x22, 0x33, 0x00};
    for (size_t i = 0; i < 4; ++i) {
        if (dest[i] != expected[i]) {
            return 2;
        }
    }

    if (memccpy(dest, src, 0xFF, 2) != NULL) {
        return 3;
    }

    return 0;
}
