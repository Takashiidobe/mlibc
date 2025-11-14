#include <string.h>

void *memrchr(const void *ptr, int value, size_t n) {
  const unsigned char *bytes = (const unsigned char *)ptr;
  unsigned char target = (unsigned char)value;

  while (n > 0) {
    if (bytes[n - 1] == target) {
      return (void *)&bytes[n - 1];
    }
    --n;
  }

  return NULL;
}
