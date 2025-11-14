#include <stddef.h>
#include <string.h>

/* Ensures stpcpy copies the source and returns a pointer to the terminating NUL. */
int main(void) {
    char buffer[8];
    char *end = stpcpy(buffer, "abc");
    if (end != buffer + 3) {
        return 1;
    }
    static const char expected[] = {'a', 'b', 'c', '\0'};
    for (size_t i = 0; i < sizeof(expected); ++i) {
        if (buffer[i] != expected[i]) {
            return 2;
        }
    }
    return 0;
}
