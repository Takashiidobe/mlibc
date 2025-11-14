#include <string.h>

/* Checks strncasecmp respects the length bound with case-insensitive compare. */
int main(void) {
    if (strncasecmp("AlphaBeta", "alphaGamma", 5) != 0) {
        return 1;
    }
    if (strncasecmp("abc", "aBd", 4) >= 0) {
        return 2;
    }
    if (strncasecmp("aBd", "abc", 4) <= 0) {
        return 3;
    }
    if (strncasecmp("abc", "ABC", 0) != 0) {
        return 4;
    }
    return 0;
}
