#include <math.h>

/* Ensures fabs() strips the sign bit while leaving positives untouched. */
int main(void) {
    if (fabs(-3.5) != 3.5) {
        return 1;
    }
    if (fabs(2.0) != 2.0) {
        return 2;
    }
    if (fabs(-0.0) != 0.0) {
        return 3;
    }
    return 0;
}
