#include <string.h>

/* Checks strcspn stops once it hits a rejected character. */
int main(void) {
    if (strcspn("hello,world", ",!") != 5) {
        return 1;
    }
    if (strcspn("abc", "xyz") != 3) {
        return 2;
    }
    if (strcspn("", "a") != 0) {
        return 3;
    }
    return 0;
}
