#include <errno.h>
#include <signal.h>

static int validate_set(const sigset_t *set) {
  if (!set) {
    errno = EINVAL;
    return 0;
  }
  return 1;
}

static int validate_sig(int sig) {
  if (sig <= 0 || sig > NSIG) {
    errno = EINVAL;
    return 0;
  }
  return 1;
}

static sigset_t sigmask(int sig) { return (sigset_t)1UL << (sig - 1); }

int sigemptyset(sigset_t *set) {
  if (!validate_set(set)) {
    return -1;
  }
  *set = 0;
  return 0;
}

int sigfillset(sigset_t *set) {
  if (!validate_set(set)) {
    return -1;
  }
  sigset_t mask = 0;
  for (int sig = 1; sig <= NSIG; ++sig) {
    mask |= sigmask(sig);
  }
  *set = mask;
  return 0;
}

int sigaddset(sigset_t *set, int sig) {
  if (!validate_set(set) || !validate_sig(sig)) {
    return -1;
  }
  *set |= sigmask(sig);
  return 0;
}

int sigdelset(sigset_t *set, int sig) {
  if (!validate_set(set) || !validate_sig(sig)) {
    return -1;
  }
  *set &= ~sigmask(sig);
  return 0;
}

int sigismember(const sigset_t *set, int sig) {
  if (!validate_set(set) || !validate_sig(sig)) {
    return -1;
  }
  return (*set & sigmask(sig)) ? 1 : 0;
}
