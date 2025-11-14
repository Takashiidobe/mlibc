#include <stddef.h>
#include <string.h>

/* Confirms memmem finds byte sequences or returns NULL when absent. */
int main(void) {
    static const unsigned char haystack[] = {0x00, 0x11, 0x22, 0x33, 0x22, 0x44};
    static const unsigned char needle[] = {0x22, 0x33};

    unsigned char *hit =
        memmem(haystack, sizeof(haystack), needle, sizeof(needle));
    if (!hit || hit != haystack + 2) {
        return 1;
    }

    static const unsigned char missing[] = {0x33, 0x55};
    if (memmem(haystack, sizeof(haystack), missing, sizeof(missing)) != NULL) {
        return 2;
    }

    if (memmem(haystack, sizeof(haystack), needle, 0) != haystack) {
        return 3;
    }

    return 0;
}
