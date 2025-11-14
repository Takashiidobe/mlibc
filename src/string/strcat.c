#include <string.h>

char *strcat(char *dest, const char *src) {
  char *out = dest;
  while (*out) {
    ++out;
  }
  while ((*out++ = *src++) != '\0') {
  }
  return dest;
}
