#include <mlibc/testing.h>

/* Verifies that the stdio testing harness captures the provided messages. */
int main(void) {
    struct __mlibc_write_ctx ctx =
        __mlibc_write_ctx_init("hello stdout\n", "oops stderr\n");
    struct __mlibc_stdio_step step = __mlibc_stdio_step_from_write(&ctx);
    return __mlibc_expect_stdio(&step, 1);
}
