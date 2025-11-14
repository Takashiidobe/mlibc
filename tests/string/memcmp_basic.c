#include <stddef.h>
#include <string.h>

/* Confirms memcmp reports equality, ordering, and respects the length bound. */
int main(void) {
    static const unsigned char lhs[] = {0x01, 0x02, 0x03, 0x04};
    static const unsigned char rhs_equal[] = {0x01, 0x02, 0x03, 0x04};
    static const unsigned char rhs_greater[] = {0x01, 0x02, 0x03, 0x05};

    if (memcmp(lhs, rhs_equal, sizeof(lhs)) != 0) {
        return 1;
    }
    if (memcmp(lhs, rhs_greater, sizeof(lhs)) >= 0) {
        return 2;
    }
    if (memcmp(rhs_greater, lhs, sizeof(lhs)) <= 0) {
        return 3;
    }
    if (memcmp(lhs, rhs_greater, 3) != 0) {
        return 4;
    }

    return 0;
}
