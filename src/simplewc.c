#include <ctype.h>
#include <errno.h>
#include <stdio.h>

#include "simplewc.h"

int simplewc_str(const char *str, size_t len, fileStats *stats) {
  if (stats == NULL || (str == NULL && (len != 0))) {
    return -EINVAL;
  }

  bool in_word = false;

  for (size_t i = 0; i < len; i++) {
    unsigned char c = (unsigned char)str[i];

    if (c == '\n')
      stats->lines++;

    if (isspace(c)) {
      in_word = false;
    } else if (!in_word) {
      stats->words++;
      in_word = true;
    }
  }

  stats->bytes += len;
  return 0;
}