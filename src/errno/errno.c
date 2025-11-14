#include <errno.h>

static int __mlibc_global_errno;

int *__mlibc_errno_location(void) { return &__mlibc_global_errno; }
