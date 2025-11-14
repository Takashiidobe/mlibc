#include <stddef.h>

/* Spot-checks ptrdiff_t, size_t, wchar_t, NULL, and offsetof. */
int main(void) {
    if (sizeof(size_t) < sizeof(void *)) {
        return 1;
    }
    if (sizeof(ptrdiff_t) < sizeof(void *)) {
        return 2;
    }
    if (NULL != 0) {
        return 3;
    }
    struct sample {
        char a;
        int b;
        char c;
    };
    if (offsetof(struct sample, b) == 0) {
        return 4;
    }
    if (sizeof(wchar_t) == 0) {
        return 5;
    }
    return 0;
}
