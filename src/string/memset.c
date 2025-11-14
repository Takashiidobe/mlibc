#include <string.h>

void *memset(void *dest, int c, size_t n) {
  unsigned char *ptr = (unsigned char *)dest;
  unsigned char value = (unsigned char)c;
  for (size_t i = 0; i < n; ++i) {
    ptr[i] = value;
  }
  return dest;
}
