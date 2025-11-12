#include <mlibc/sys.h>
#include <unistd.h>

#define __NR_dup2 63

int dup2(int oldfd, int newfd) {
  return (int)__mlibc_syscall2(__NR_dup2, oldfd, newfd);
}
