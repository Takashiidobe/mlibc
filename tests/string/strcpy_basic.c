#include <stddef.h>
#include <string.h>

/* Validates strcpy copies the source including the NUL terminator. */
int main(void) {
    char buffer[8];
    if (strcpy(buffer, "foo") != buffer) {
        return 1;
    }
    static const char expected[] = {'f', 'o', 'o', '\0'};
    for (size_t i = 0; i < sizeof(expected); ++i) {
        if (buffer[i] != expected[i]) {
            return 2;
        }
    }
    return 0;
}
