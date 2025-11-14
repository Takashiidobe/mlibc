#include <string.h>

/* Confirms strpbrk finds the first character from the accept set. */
int main(void) {
    const char *text = "abcdef";

    char *hit = strpbrk(text, "xzde");
    if (!hit || hit != text + 3) {
        return 1;
    }
    if (strpbrk(text, "xyz") != NULL) {
        return 2;
    }
    if (strpbrk("", "a") != NULL) {
        return 3;
    }
    return 0;
}
