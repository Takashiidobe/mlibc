#include <string.h>

/* Validates strstr finds the first occurrence or returns NULL. */
int main(void) {
    const char *text = "hello world";

    char *hit = strstr(text, "lo w");
    if (!hit || hit != text + 3) {
        return 1;
    }
    if (strstr(text, "missing") != NULL) {
        return 2;
    }
    if (strstr(text, "") != text) {
        return 3;
    }

    return 0;
}
