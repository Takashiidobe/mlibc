#include <string.h>

/* Ensures strcmp reports zero for matches and ordering for first diff char. */
int main(void) {
    if (strcmp("abc", "abc") != 0) {
        return 1;
    }
    if (strcmp("abc", "abd") >= 0) {
        return 2;
    }
    if (strcmp("abd", "abc") <= 0) {
        return 3;
    }
    if (strcmp("", "") != 0) {
        return 4;
    }
    return 0;
}
