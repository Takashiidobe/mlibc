#include <string.h>

static int is_delim(char ch, const char *delim) {
  while (*delim) {
    if (*delim == ch) {
      return 1;
    }
    ++delim;
  }
  return 0;
}

char *strtok(char *s, const char *delim) {
  static char *saved;
  if (s == NULL) {
    s = saved;
  }
  if (s == NULL) {
    return NULL;
  }

  while (*s && is_delim(*s, delim)) {
    ++s;
  }
  if (*s == '\0') {
    saved = NULL;
    return NULL;
  }

  char *token = s;
  while (*s && !is_delim(*s, delim)) {
    ++s;
  }
  if (*s) {
    *s = '\0';
    saved = s + 1;
  } else {
    saved = NULL;
  }
  return token;
}
