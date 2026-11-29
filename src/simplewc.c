#define _POSIX_C_SOURCE 200809L /* getline() */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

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

int simplewc_file(const char *filename, fileStats *stats) {

  fileStats st = {0};
  char *line = NULL;
  size_t cap = 0;
  ssize_t n;
  int ret = 0;
  FILE *f;

  if (!filename || !stats) {
    return -EINVAL;
  }

  f = fopen(filename, "r");
  if (!f)
    return -errno;

  /* getline returns the real length, so \0 bytes are counted */
  errno = 0;
  while ((n = getline(&line, &cap, f)) != -1) {
    ret = simplewc_str(line, n, &st);
    if (ret < 0)
      goto out;
  }

  if (ferror(f) || !feof(f)) {
    ret = errno ? -errno : -EIO;
    goto out;
  }

  stats->lines += st.lines;
  stats->words += st.words;
  stats->bytes += st.bytes;
  ret = 0;

out:
  free(line);
  fclose(f);
  return ret;
}