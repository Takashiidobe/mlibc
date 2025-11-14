#include <ctype.h>

/* Ensures toupper/tolower convert ASCII letters and leave others intact. */
int main(void) {
    if (tolower('A') != 'a' || tolower('z') != 'z') {
        return 1;
    }
    if (toupper('a') != 'A' || toupper('Z') != 'Z') {
        return 2;
    }
    if (toupper('1') != '1' || tolower('1') != '1') {
        return 3;
    }
    return 0;
}
