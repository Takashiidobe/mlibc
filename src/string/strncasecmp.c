#include <string.h>

static unsigned char to_lower(unsigned char ch) {
  if (ch >= 'A' && ch <= 'Z') {
    return ch - 'A' + 'a';
  }
  return ch;
}

int strncasecmp(const char *lhs, const char *rhs, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    unsigned char a = to_lower((unsigned char)lhs[i]);
    unsigned char b = to_lower((unsigned char)rhs[i]);
    if (a != b) {
      return (int)a - (int)b;
    }
    if (lhs[i] == '\0') {
      return 0;
    }
  }
  return 0;
}
