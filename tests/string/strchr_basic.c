#include <stddef.h>
#include <string.h>

/* Checks strchr finds the first occurrence and the terminator when requested. */
int main(void) {
    const char *word = "banana";

    char *hit = strchr(word, 'a');
    if (!hit || hit != word + 1) {
        return 1;
    }
    hit = strchr(word, 'x');
    if (hit != NULL) {
        return 2;
    }
    hit = strchr(word, '\0');
    if (!hit || *hit != '\0') {
        return 3;
    }
    return 0;
}
