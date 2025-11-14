#include <ctype.h>

/* Validates isdigit/isalnum/isxdigit behavior for numeric ranges. */
int main(void) {
    if (!isdigit('5') || isdigit('g')) {
        return 1;
    }
    if (!isalnum('5') || !isalnum('g')) {
        return 2;
    }
    if (isalnum('#')) {
        return 3;
    }
    if (!isxdigit('A') || !isxdigit('f')) {
        return 4;
    }
    if (isxdigit('g')) {
        return 5;
    }
    return 0;
}
