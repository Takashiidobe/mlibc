#include <errno.h>
#include <limits.h>
#include <time.h>
#include <unistd.h>

unsigned int sleep(unsigned int seconds) {
  struct timespec req = {
      .tv_sec = (time_t)seconds,
      .tv_nsec = 0,
  };

  while (1) {
    struct timespec rem = {0, 0};
    if (nanosleep(&req, &rem) == 0) {
      return 0;
    }
    if (errno != EINTR) {
      unsigned int remaining = (unsigned int)req.tv_sec;
      if (req.tv_nsec && remaining != UINT_MAX) {
        ++remaining;
      }
      return remaining;
    }
    req = rem;
  }
}
