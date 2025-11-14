#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int dup2(int oldfd, int newfd) {
  if (newfd < 0) {
    errno = EBADF;
    return -1;
  }

  if (oldfd == newfd) {
    if (fcntl(oldfd, F_GETFD) < 0) {
      return -1;
    }
    return newfd;
  }

  if (close(newfd) < 0 && errno != EBADF) {
    return -1;
  }

  return fcntl(oldfd, F_DUPFD, newfd);
}
