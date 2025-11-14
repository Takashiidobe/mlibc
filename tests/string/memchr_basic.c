#include <stddef.h>
#include <string.h>

/* Ensures memchr finds the first match, respects length, and returns NULL otherwise. */
int main(void) {
    static const unsigned char data[] = {0x00, 0x11, 0x22, 0x33, 0x22};

    unsigned char *hit = memchr(data, 0x22, sizeof(data));
    if (!hit) {
        return 1;
    }
    if ((size_t)(hit - data) != 2) {
        return 2;
    }

    hit = memchr(data, 0x22, 3);
    if (!hit || (size_t)(hit - data) != 2) {
        return 3;
    }

    if (memchr(data, 0x22, 2) != NULL) {
        return 4;
    }
    if (memchr(data, 0xFF, sizeof(data)) != NULL) {
        return 5;
    }

    return 0;
}
