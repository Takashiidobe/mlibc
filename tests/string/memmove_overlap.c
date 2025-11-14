#include <stddef.h>
#include <string.h>

/* Validates memmove handles forward and backward overlap correctly. */
int main(void) {
    char buffer[] = {0, 1, 2, 3, 4, 5, 6, 7};

    if (memmove(buffer + 2, buffer, 4) != buffer + 2) {
        return 1;
    }
    static const char expected_forward[] = {0, 1, 0, 1, 2, 3, 6, 7};
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        if (buffer[i] != expected_forward[i]) {
            return 2;
        }
    }

    if (memmove(buffer, buffer + 2, 4) != buffer) {
        return 3;
    }
    static const char expected_backward[] = {0, 1, 2, 3, 2, 3, 6, 7};
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        if (buffer[i] != expected_backward[i]) {
            return 4;
        }
    }

    return 0;
}
