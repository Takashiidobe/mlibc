#include <stddef.h>
#include <string.h>

/* Validates mempcpy copies bytes and returns dest + n. */
int main(void) {
    unsigned char dest[5] = {0};
    static const unsigned char src[] = {1, 2, 3, 4, 5};

    void *ret = mempcpy(dest, src, sizeof(src));
    if (ret != dest + sizeof(src)) {
        return 1;
    }
    for (size_t i = 0; i < sizeof(src); ++i) {
        if (dest[i] != src[i]) {
            return 2;
        }
    }

    if (mempcpy(dest, src, 0) != dest) {
        return 3;
    }

    return 0;
}
