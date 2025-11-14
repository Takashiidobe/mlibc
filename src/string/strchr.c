#include <string.h>

char *strchr(const char *s, int c) {
  char target = (char)c;
  while (*s) {
    if (*s == target) {
      return (char *)s;
    }
    ++s;
  }
  if (target == '\0') {
    return (char *)s;
  }
  return NULL;
}
