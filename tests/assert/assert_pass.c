#include <assert.h>

static volatile int g_flag = 1;

int main(void) {
    int value = g_flag;
    assert(value);
    return 0;
}
