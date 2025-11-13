#include <math.h>

/* Checks sin() for well-known angles within a small tolerance. */
static int within_eps(double value, double expected, double eps) {
    double diff = value - expected;
    if (diff < 0.0) {
        diff = -diff;
    }
    return diff <= eps;
}

int main(void) {
    static const double half_pi = 1.5707963267948966;

    if (!within_eps(sin(0.0), 0.0, 1e-12)) {
        return 1;
    }
    if (!within_eps(sin(half_pi), 1.0, 1e-12)) {
        return 2;
    }
    return 0;
}
