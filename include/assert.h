#ifndef MLIBC_ASSERT_H
#define MLIBC_ASSERT_H

__attribute__((noreturn))
void __mlibc_assert_fail(void);

#ifndef NDEBUG
#define assert(expr) ((expr) ? (void)0 : __mlibc_assert_fail())
#else
#define assert(expr) ((void)0)
#endif

#endif /* MLIBC_ASSERT_H */
