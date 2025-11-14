#include <stdint.h>

/* Spot-checks fixed-width and pointer-width integer definitions. */
int main(void) {
    if (sizeof(int8_t) != 1 || INT8_MAX != 127 || INT8_MIN != -128) {
        return 1;
    }
    if (sizeof(uint16_t) != 2 || UINT16_MAX != 0xFFFF) {
        return 2;
    }
    if (sizeof(int32_t) != 4 || INT32_MAX < 2000000000) {
        return 3;
    }
    if (sizeof(int64_t) != 8 || INT64_MAX < 900000000000000000LL) {
        return 4;
    }
    if (sizeof(intptr_t) != sizeof(void *) || INTPTR_MAX < 0x7FFF) {
        return 5;
    }
    if (UINTPTR_MAX < (uintptr_t)INTPTR_MAX) {
        return 6;
    }
    if (SIZE_MAX < 65535) {
        return 7;
    }
    return 0;
}
