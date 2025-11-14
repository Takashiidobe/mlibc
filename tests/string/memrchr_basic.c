#include <stddef.h>
#include <string.h>

/* Confirms memrchr returns the last matching byte or NULL when absent. */
int main(void) {
    static const unsigned char data[] = {0x00, 0x11, 0x22, 0x33, 0x22, 0x44};

    unsigned char *hit = memrchr(data, 0x22, sizeof(data));
    if (!hit) {
        return 1;
    }
    if ((size_t)(hit - data) != 4) {
        return 2;
    }

    hit = memrchr(data, 0x22, 4);
    if (!hit || (size_t)(hit - data) != 2) {
        return 3;
    }

    if (memrchr(data, 0x55, sizeof(data)) != NULL) {
        return 4;
    }
    if (memrchr(data, 0x22, 2) != NULL) {
        return 5;
    }

    return 0;
}
