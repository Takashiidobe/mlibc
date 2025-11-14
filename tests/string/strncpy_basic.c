#include <stddef.h>
#include <string.h>

/* Ensures strncpy copies up to n and zero-pads the remainder. */
int main(void) {
    char buffer[6] = {'x', 'x', 'x', 'x', 'x', 'x'};

    if (strncpy(buffer, "abc", sizeof(buffer)) != buffer) {
        return 1;
    }
    static const char expected_full[] = {'a', 'b', 'c', '\0', '\0', '\0'};
    for (size_t i = 0; i < sizeof(expected_full); ++i) {
        if (buffer[i] != expected_full[i]) {
            return 2;
        }
    }

    for (size_t i = 0; i < sizeof(buffer); ++i) {
        buffer[i] = 'x';
    }

    if (strncpy(buffer, "abcdef", 3) != buffer) {
        return 3;
    }
    static const char expected_partial[] = {'a', 'b', 'c', 'x', 'x', 'x'};
    for (size_t i = 0; i < sizeof(expected_partial); ++i) {
        if (buffer[i] != expected_partial[i]) {
            return 4;
        }
    }

    return 0;
}
