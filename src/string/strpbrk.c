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

char *strpbrk(const char *s, const char *accept) {
  while (*s) {
    if (contains(accept, *s)) {
      return (char *)s;
    }
    ++s;
  }
  return NULL;
}
