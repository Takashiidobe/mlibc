#include <string.h>

static unsigned char to_lower(unsigned char ch) {
  if (ch >= 'A' && ch <= 'Z') {
    return ch - 'A' + 'a';
  }
  return ch;
}

int strcasecmp(const char *lhs, const char *rhs) {
  while (*lhs && *rhs) {
    unsigned char a = to_lower((unsigned char)*lhs);
    unsigned char b = to_lower((unsigned char)*rhs);
    if (a != b) {
      return (int)a - (int)b;
    }
    ++lhs;
    ++rhs;
  }
  unsigned char a = to_lower((unsigned char)*lhs);
  unsigned char b = to_lower((unsigned char)*rhs);
  return (int)a - (int)b;
}
