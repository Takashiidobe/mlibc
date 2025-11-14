#include <string.h>

static int contains(const char *set, char ch) {
  while (*set) {
    if (*set == ch) {
      return 1;
    }
    ++set;
  }
  return 0;
}

size_t strcspn(const char *s, const char *reject) {
  size_t len = 0;
  while (s[len] && !contains(reject, s[len])) {
    ++len;
  }
  return len;
}
