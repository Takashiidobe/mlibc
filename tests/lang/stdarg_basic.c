#include <stdarg.h>

/* Checks va_start/va_arg/va_copy deliver expected values. */
static int sum_ints(int count, ...) {
    va_list ap;
    va_start(ap, count);
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += va_arg(ap, int);
    }
    va_end(ap);
    return total;
}

static double sum_doubles(int count, ...) {
    va_list ap;
    va_start(ap, count);
    double total = 0.0;
    for (int i = 0; i < count; ++i) {
        total += va_arg(ap, double);
    }
    va_end(ap);
    return total;
}

static int copy_first(int marker, ...) {
    va_list ap;
    va_list copy;
    va_start(ap, marker);
    va_copy(copy, ap);
    int first = va_arg(ap, int);
    int copied = va_arg(copy, int);
    va_end(ap);
    va_end(copy);
    return first == copied;
}

int main(void) {
    if (sum_ints(3, 1, 2, 3) != 6) {
        return 1;
    }
    double total = sum_doubles(2, 1.5, 2.5);
    if (total < 4.0 || total > 4.1) {
        return 2;
    }
    if (!copy_first(0, 42, 7)) {
        return 3;
    }
    return 0;
}
