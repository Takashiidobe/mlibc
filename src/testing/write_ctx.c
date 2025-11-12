#include <string.h>
#include <unistd.h>
#include <mlibc/testing.h>

struct __mlibc_write_ctx __mlibc_write_ctx_init(const char *stdout_msg,
                                                const char *stderr_msg) {
    struct __mlibc_write_ctx ctx;
    ctx.stdout_msg = stdout_msg ? stdout_msg : "";
    ctx.stderr_msg = stderr_msg ? stderr_msg : "";
    ctx.stdout_len = strlen(ctx.stdout_msg);
    ctx.stderr_len = strlen(ctx.stderr_msg);
    return ctx;
}

int __mlibc_write_ctx_run(struct __mlibc_write_ctx *ctx) {
    if (!ctx) {
        return 1;
    }
    if (ctx->stdout_len > 0) {
        if (write(1, ctx->stdout_msg, ctx->stdout_len) != (ssize_t)ctx->stdout_len) {
            return 2;
        }
    }
    if (ctx->stderr_len > 0) {
        if (write(2, ctx->stderr_msg, ctx->stderr_len) != (ssize_t)ctx->stderr_len) {
            return 3;
        }
    }
    return 0;
}

static int __mlibc_write_ctx_adapter(void *arg) {
    return __mlibc_write_ctx_run((struct __mlibc_write_ctx *)arg);
}

struct __mlibc_stdio_step __mlibc_stdio_step_from_write(struct __mlibc_write_ctx *ctx) {
    struct __mlibc_stdio_step step;
    step.expected_stdout = ctx ? ctx->stdout_msg : "";
    step.expected_stderr = ctx ? ctx->stderr_msg : "";
    step.fn = __mlibc_write_ctx_adapter;
    step.ctx = ctx;
    return step;
}
