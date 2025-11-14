#include <stddef.h>
#include <string.h>

/* Ensures strncat appends up to n chars and keeps the buffer NUL-terminated. */
int main(void) {
    char buffer[10] = "foo";

    if (strncat(buffer, "barbaz", 3) != buffer) {
        return 1;
    }
    static const char expected_partial[] = {'f', 'o', 'o', 'b', 'a', 'r', '\0'};
    for (size_t i = 0; i < sizeof(expected_partial); ++i) {
        if (buffer[i] != expected_partial[i]) {
            return 2;
        }
    }

    if (strncat(buffer, "", 2) != buffer) {
        return 3;
    }
    if (strcmp(buffer, "foobar") != 0) {
        return 4;
    }

    if (strncat(buffer, "XY", 10) != buffer) {
        return 5;
    }
    if (strcmp(buffer, "foobarXY") != 0) {
        return 6;
    }

    return 0;
}
