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

size_t strspn(const char *s, const char *accept) {
  size_t len = 0;
  while (s[len] && contains(accept, s[len])) {
    ++len;
  }
  return len;
}
