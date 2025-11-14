#include <string.h>

/* Checks strncmp respects the length bound and ordering semantics. */
int main(void) {
    if (strncmp("abcdef", "abcxyz", 3) != 0) {
        return 1;
    }
    if (strncmp("abc", "abd", 4) >= 0) {
        return 2;
    }
    if (strncmp("abd", "abc", 4) <= 0) {
        return 3;
    }
    if (strncmp("abc", "abc", 0) != 0) {
        return 4;
    }
    return 0;
}
