#include <stddef.h>
#include <string.h>

/* Confirms strcat appends at the NUL terminator and returns dest. */
int main(void) {
    char buffer[12] = "foo";

    if (strcat(buffer, "bar") != buffer) {
        return 1;
    }

    static const char expected[] = {'f', 'o', 'o', 'b', 'a', 'r', '\0'};
    for (size_t i = 0; i < sizeof(expected); ++i) {
        if (buffer[i] != expected[i]) {
            return 2;
        }
    }

    if (strcat(buffer, "") != buffer) {
        return 3;
    }
    if (strcmp(buffer, "foobar") != 0) {
        return 4;
    }

    return 0;
}
