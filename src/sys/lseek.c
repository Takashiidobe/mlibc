#include <mlibc/sys.h>
#include <mlibc/syscall.h>
#include <sys/types.h>

off_t lseek(int fd, off_t offset, int whence) {
  long ret = __mlibc_syscall3(__NR_lseek, fd, (long)offset, whence);
  return (off_t)__mlibc_syscall_ret(ret);
}
