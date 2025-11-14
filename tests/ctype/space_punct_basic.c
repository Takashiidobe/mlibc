#include <ctype.h>

/* Checks whitespace/control/printable categories plus punctuation. */
int main(void) {
    if (!isspace(' ') || !isspace('\n') || isspace('A')) {
        return 1;
    }
    if (!iscntrl('\n') || iscntrl('A')) {
        return 2;
    }
    if (!isprint('A') || isprint('\n')) {
        return 3;
    }
    if (!isgraph('A') || isgraph(' ')) {
        return 4;
    }
    if (!ispunct('!') || ispunct('A') || ispunct(' ')) {
        return 5;
    }
    return 0;
}
