#define _POSIX_C_SOURCE 200809L /* mkstemp() */

#include <errno.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "harness.h"

int checks = 0;
int failures = 0;

void expect_int(const char *fn, int line, const char *expr, int got, int want) {
  checks++;

  if (got == want)
    return;

  failures++;
  fprintf(stderr, "FAIL %s:%d: %s = %d, want %d\n", fn, line, expr, got, want);
}

void expect_stats(const char *fn, int line, const fileStats *st, uint64_t l,
                  uint64_t w, uint64_t c) {
  checks++;

  if (st->lines == l && st->words == w && st->bytes == c)
    return;

  failures++;
  fprintf(stderr,
          "FAIL %s:%d: got %" PRIu64 " %" PRIu64 " %" PRIu64 ", want %" PRIu64
          " %" PRIu64 " %" PRIu64 "\n",
          fn, line, st->lines, st->words, st->bytes, l, w, c);
}

int make_file(char *path, const char *data, size_t len) {
  int fd;
  ssize_t n;

  fd = mkstemp(path);
  if (fd < 0)
    return -errno;

  n = write(fd, data, len);
  if (n != (ssize_t)len) {
    int err = n < 0 ? errno : EIO;
    close(fd);
    unlink(path);
    return -err;
  }

  close(fd);
  return 0;
}

void expect_file_error(const char *fn, int line, const char *name,
                       fileStats *stats, int want) {
  fileStats before = {0};

  if (stats)
    before = *stats;

  expect_int(fn, line, "simplewc_file()", simplewc_file(name, stats), want);

  if (stats)
    expect_stats(fn, line, stats, before.lines, before.words, before.bytes);
}
