#include <ctype.h>

/* Ensures isalpha/islower/isupper match ASCII expectations. */
int main(void) {
    if (!isalpha('A') || !isalpha('z')) {
        return 1;
    }
    if (isalpha('0') || isalpha('-')) {
        return 2;
    }
    if (!isupper('Z') || isupper('a')) {
        return 3;
    }
    if (!islower('m') || islower('M')) {
        return 4;
    }
    return 0;
}
