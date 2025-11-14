#include <ctype.h>

static int is_between(int c, int low, int high) {
  return c >= low && c <= high;
}

int isalpha(int c) {
  return is_between(c, 'A', 'Z') || is_between(c, 'a', 'z');
}

int isdigit(int c) { return is_between(c, '0', '9'); }

int isalnum(int c) { return isalpha(c) || isdigit(c); }

int iscntrl(int c) { return (c >= 0 && c <= 0x1F) || c == 0x7F; }

int islower(int c) { return is_between(c, 'a', 'z'); }

int isupper(int c) { return is_between(c, 'A', 'Z'); }

int isspace(int c) {
  switch (c) {
  case ' ':
  case '\f':
  case '\n':
  case '\r':
  case '\t':
  case '\v':
    return 1;
  default:
    return 0;
  }
}

int isprint(int c) { return is_between(c, 0x20, 0x7E); }

int isgraph(int c) { return is_between(c, 0x21, 0x7E); }

int ispunct(int c) { return isprint(c) && !isalnum(c) && !isspace(c); }

int isxdigit(int c) {
  return isdigit(c) || is_between(c, 'a', 'f') || is_between(c, 'A', 'F');
}

int tolower(int c) {
  if (isupper(c)) {
    return c - 'A' + 'a';
  }
  return c;
}

int toupper(int c) {
  if (islower(c)) {
    return c - 'a' + 'A';
  }
  return c;
}
