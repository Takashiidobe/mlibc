#include <math.h>

/* Checks cos() for well-known angles within a small tolerance. */
static int within_eps(double value, double expected, double eps) {
    double diff = value - expected;
    if (diff < 0.0) {
        diff = -diff;
    }
    return diff <= eps;
}

int main(void) {
    static const double pi = 3.141592653589793;

    if (!within_eps(cos(0.0), 1.0, 1e-12)) {
        return 1;
    }
    if (!within_eps(cos(pi), -1.0, 1e-12)) {
        return 2;
    }
    return 0;
}
