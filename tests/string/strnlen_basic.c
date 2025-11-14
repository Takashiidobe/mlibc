#include <string.h>

/* Verifies strnlen stops at maxlen and counts until NUL otherwise. */
int main(void) {
    if (strnlen("hello", 10) != 5) {
        return 1;
    }
    if (strnlen("hello", 3) != 3) {
        return 2;
    }
    if (strnlen("", 5) != 0) {
        return 3;
    }
    return 0;
}
