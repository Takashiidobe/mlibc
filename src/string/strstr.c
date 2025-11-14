#include <string.h>

char *strstr(const char *haystack, const char *needle) {
  if (!*needle) {
    return (char *)haystack;
  }

  for (const char *h = haystack; *h; ++h) {
    const char *h_it = h;
    const char *n_it = needle;
    while (*h_it && *n_it && *h_it == *n_it) {
      ++h_it;
      ++n_it;
    }
    if (*n_it == '\0') {
      return (char *)h;
    }
    if (*h_it == '\0') {
      return NULL;
    }
  }

  return NULL;
}
