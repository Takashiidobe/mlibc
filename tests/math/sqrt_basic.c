#include <math.h>

/* Validates sqrt() returns exact roots for perfect squares. */
int main(void) {
    if (sqrt(0.0) != 0.0) {
        return 1;
    }
    if (sqrt(4.0) != 2.0) {
        return 2;
    }
    if (sqrt(9.0) != 3.0) {
        return 3;
    }
    return 0;
}
