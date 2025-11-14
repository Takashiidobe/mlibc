#include <string.h>

void *memchr(const void *ptr, int value, size_t n) {
  const unsigned char *bytes = (const unsigned char *)ptr;
  unsigned char target = (unsigned char)value;
  for (size_t i = 0; i < n; ++i) {
    if (bytes[i] == target) {
      return (void *)&bytes[i];
    }
  }
  return NULL;
}
