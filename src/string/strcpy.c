#include <string.h>

char *strcpy(char *dest, const char *src) {
  char *out = dest;
  while ((*out++ = *src++) != '\0') {
  }
  return dest;
}
