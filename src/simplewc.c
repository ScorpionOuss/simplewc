#define _POSIX_C_SOURCE 200809L /* getline() */

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

static void print_stats(const fileStats *st, const char *filename) {
  printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %s\n", st->lines, st->words,
         st->bytes, filename);
}

int simplewc(const char **fileNames, int fileCount) {
  fileStats total = {0};
  int first_err = 0;
  int ret;

  if (!fileNames || fileCount <= 0) {
    fprintf(stderr, "Invalid file list\n");
    return -EINVAL;
  }

  for (int i = 0; i < fileCount; i++) {
    if (!fileNames[i]) {
      fprintf(stderr, "Invalid file name at index %d\n", i);
      return -EINVAL;
    }
  }

  for (int i = 0; i < fileCount; i++) {
    fileStats st = {0};
    ret = simplewc_file(fileNames[i], &st);
    if (ret) {
      /* Keep the error between the lines of the files around it */
      fflush(stdout);
      fprintf(stderr, "Failed to process %s: %s\n", fileNames[i],
              strerror(-ret));
      if (!first_err)
        first_err = ret;
      continue;
    }
    print_stats(&st, fileNames[i]);
    total.lines += st.lines;
    total.words += st.words;
    total.bytes += st.bytes;
  }

  if (fileCount > 1)
    print_stats(&total, "total");

  return first_err;
}