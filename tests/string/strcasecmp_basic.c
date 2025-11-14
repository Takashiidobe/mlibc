#include <string.h>

/* Validates strcasecmp compares case-insensitively. */
int main(void) {
    if (strcasecmp("Hello", "hello") != 0) {
        return 1;
    }
    if (strcasecmp("abc", "abd") >= 0) {
        return 2;
    }
    if (strcasecmp("abd", "abc") <= 0) {
        return 3;
    }
    if (strcasecmp("abc", "ABCDEF") >= 0) {
        return 4;
    }
    return 0;
}
