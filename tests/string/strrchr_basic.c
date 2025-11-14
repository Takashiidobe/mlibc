#include <string.h>

/* Ensures strrchr finds the final match or NULL when absent. */
int main(void) {
    const char *word = "banana";

    char *hit = strrchr(word, 'a');
    if (!hit || hit != word + 5) {
        return 1;
    }
    hit = strrchr(word, 'x');
    if (hit != NULL) {
        return 2;
    }
    hit = strrchr(word, '\0');
    if (!hit || *hit != '\0') {
        return 3;
    }
    return 0;
}
