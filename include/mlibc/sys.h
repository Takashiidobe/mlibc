#ifndef MLIBC_SYS_H
#define MLIBC_SYS_H

#include <errno.h>

__attribute__((noreturn))
void __mlibc_exit(int status);

static inline long __mlibc_syscall_ret(long ret) {
    if (ret < 0 && ret >= -4095) {
        errno = (int)-ret;
        return -1;
    }
    return ret;
}

static inline long __mlibc_syscall1(long number, long arg1) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1)
                     : "memory");
    return d0;
}

static inline long __mlibc_syscall2(long number, long arg1, long arg2) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    register long d2 __asm__("d2") = arg2;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1), "r"(d2)
                     : "memory");
    return d0;
}

static inline long __mlibc_syscall3(long number, long arg1, long arg2, long arg3) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    register long d2 __asm__("d2") = arg2;
    register long d3 __asm__("d3") = arg3;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1), "r"(d2), "r"(d3)
                     : "memory");
    return d0;
}

static inline long __mlibc_syscall4(long number, long arg1, long arg2, long arg3, long arg4) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    register long d2 __asm__("d2") = arg2;
    register long d3 __asm__("d3") = arg3;
    register long d4 __asm__("d4") = arg4;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1), "r"(d2), "r"(d3), "r"(d4)
                     : "memory");
    return d0;
}

static inline long __mlibc_syscall5(long number, long arg1, long arg2, long arg3, long arg4, long arg5) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    register long d2 __asm__("d2") = arg2;
    register long d3 __asm__("d3") = arg3;
    register long d4 __asm__("d4") = arg4;
    register long d5 __asm__("d5") = arg5;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1), "r"(d2), "r"(d3), "r"(d4), "r"(d5)
                     : "memory");
    return d0;
}

static inline long __mlibc_syscall6(long number, long arg1, long arg2, long arg3, long arg4, long arg5, long arg6) {
    register long d0 __asm__("d0") = number;
    register long d1 __asm__("d1") = arg1;
    register long d2 __asm__("d2") = arg2;
    register long d3 __asm__("d3") = arg3;
    register long d4 __asm__("d4") = arg4;
    register long d5 __asm__("d5") = arg5;
    register long a0 __asm__("a0") = arg6;
    __asm__ volatile("trap #0"
                     : "+r"(d0)
                     : "r"(d1), "r"(d2), "r"(d3), "r"(d4), "r"(d5), "r"(a0)
                     : "memory");
    return d0;
}

#endif /* MLIBC_SYS_H */
