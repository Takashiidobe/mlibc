#include <stdbool.h>

/* Confirms stdbool defines bool/true/false and maps to _Bool semantics. */
int main(void) {
    bool flag = true;
    if (!flag) {
        return 1;
    }

    bool values[2] = {true, false};
    if (!values[0] || values[1]) {
        return 2;
    }

    values[1] = (bool)3;
    if (!values[1]) {
        return 3;
    }

    return 0;
}
