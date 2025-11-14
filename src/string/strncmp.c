#include <string.h>

int strncmp(const char *lhs, const char *rhs, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    unsigned char a = (unsigned char)lhs[i];
    unsigned char b = (unsigned char)rhs[i];
    if (a != b) {
      return a - b;
    }
    if (a == '\0') {
      return 0;
    }
  }
  return 0;
}
