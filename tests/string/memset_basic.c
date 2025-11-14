#include <stddef.h>
#include <string.h>

/* Validates memset fills the requested region and preserves other bytes. */
int main(void) {
    char buffer[8];

    if (memset(buffer, 0x41, sizeof(buffer)) != buffer) {
        return 1;
    }
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        if (buffer[i] != 0x41) {
            return 2;
        }
    }

    if (memset(buffer + 2, 0x00, 3) != buffer + 2) {
        return 3;
    }
    for (size_t i = 0; i < sizeof(buffer); ++i) {
        char expected = 0x41;
        if (i >= 2 && i < 5) {
            expected = 0x00;
        }
        if (buffer[i] != expected) {
            return 4;
        }
    }

    return 0;
}
