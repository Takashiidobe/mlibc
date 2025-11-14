#include <string.h>

char *strncat(char *dest, const char *src, size_t n) {
  char *out = dest;
  while (*out) {
    ++out;
  }
  size_t i = 0;
  for (; i < n && src[i] != '\0'; ++i) {
    out[i] = src[i];
  }
  out[i] = '\0';
  return dest;
}
