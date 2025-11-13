#include <assert.h>

/* Confirms assert() leaves execution alone when the condition is true. */
int main(void) {
    volatile int condition = 1;
    assert(condition);
    return 0;
}
