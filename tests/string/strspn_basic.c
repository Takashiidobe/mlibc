#include <string.h>

/* Ensures strspn counts only the leading accepted characters. */
int main(void) {
    if (strspn("abc123", "abc") != 3) {
        return 1;
    }
    if (strspn("123", "abc") != 0) {
        return 2;
    }
    if (strspn("", "abc") != 0) {
        return 3;
    }
    return 0;
}
