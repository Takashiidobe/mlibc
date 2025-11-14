#include <string.h>

char *strchrnul(const char *s, int c) {
  char target = (char)c;
  while (*s && *s != target) {
    ++s;
  }
  return (char *)s;
}
