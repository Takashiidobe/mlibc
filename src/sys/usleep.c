#include <errno.h>
#include <time.h>
#include <unistd.h>

int usleep(useconds_t usec) {
  struct timespec req = {
      .tv_sec = (time_t)(usec / 1000000u),
      .tv_nsec = (long)(usec % 1000000u) * 1000,
  };

  while (1) {
    struct timespec rem = {0, 0};
    if (nanosleep(&req, &rem) == 0) {
      return 0;
    }
    if (errno != EINTR) {
      return -1;
    }
    req = rem;
  }
}
