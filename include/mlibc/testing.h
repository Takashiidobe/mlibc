#ifndef MLIBC_TESTING_H
#define MLIBC_TESTING_H

#include <stddef.h>

typedef int (*__mlibc_step_fn)(void *ctx);

struct __mlibc_stdio_step {
    const char *expected_stdout;
    const char *expected_stderr;
    __mlibc_step_fn fn;
    void *ctx;
};

struct __mlibc_write_ctx {
    const char *stdout_msg;
    const char *stderr_msg;
    size_t stdout_len;
    size_t stderr_len;
};

struct __mlibc_write_ctx __mlibc_write_ctx_init(const char *stdout_msg,
                                                const char *stderr_msg);
int __mlibc_write_ctx_run(struct __mlibc_write_ctx *ctx);
struct __mlibc_stdio_step __mlibc_stdio_step_from_write(struct __mlibc_write_ctx *ctx);

int __mlibc_expect_stdio(const struct __mlibc_stdio_step *steps, int step_count);

#endif /* MLIBC_TESTING_H */
