#include <string.h>

/* Confirms strchrnul finds a match or returns the pointer to the terminator. */
int main(void) {
    const char *word = "banana";

    char *hit = strchrnul(word, 'n');
    if (!hit || hit != word + 2) {
        return 1;
    }

    hit = strchrnul(word, 'x');
    if (!hit || *hit != '\0') {
        return 2;
    }

    return 0;
}
