#include <string.h>

char *strrchr(const char *s, int c) {
  char target = (char)c;
  const char *last = NULL;

  while (*s) {
    if (*s == target) {
      last = s;
    }
    ++s;
  }
  if (target == '\0') {
    return (char *)s;
  }
  return (char *)last;
}
