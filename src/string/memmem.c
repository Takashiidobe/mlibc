#include <string.h>

void *memmem(const void *haystack, size_t haystack_len, const void *needle,
             size_t needle_len) {
  const unsigned char *h = (const unsigned char *)haystack;
  const unsigned char *n = (const unsigned char *)needle;

  if (needle_len == 0) {
    return (void *)h;
  }
  if (needle_len > haystack_len) {
    return NULL;
  }

  for (size_t i = 0; i + needle_len <= haystack_len; ++i) {
    size_t j = 0;
    while (j < needle_len && h[i + j] == n[j]) {
      ++j;
    }
    if (j == needle_len) {
      return (void *)(h + i);
    }
  }

  return NULL;
}
