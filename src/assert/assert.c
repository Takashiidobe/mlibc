#include "assert.h"
#include "mlibc/sys.h"

void __mlibc_assert_fail(void) {
    __mlibc_exit(134);
}
