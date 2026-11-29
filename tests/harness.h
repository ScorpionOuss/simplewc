#ifndef HARNESS_H
#define HARNESS_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "simplewc.h"

/* A string literal and its length, so embedded `\0` are counted. */
#define LIT(s) (s), (sizeof(s) - 1)

extern int checks;
extern int failures;

void expect_int(const char *fn, int line, const char *expr, int got, int want);
void expect_stats(const char *fn, int line, const fileStats *st, uint64_t l,
                  uint64_t w, uint64_t c);

void expect_file_error(const char *fn, int line, const char *name,
                       fileStats *stats, int want);

#define EXPECT_INT(got, want)                                                  \
  expect_int(__func__, __LINE__, #got, (got), (want))

#define EXPECT_STATS(st, l, w, c)                                              \
  expect_stats(__func__, __LINE__, (&st), (l), (w), (c))

/* Template for make_file(): mkstemp() replaces the XXXXXX in place. */
#define TMP_TEMPLATE "/tmp/simplewc.XXXXXX"

#define EXPECT_FILE(st, l, w, b, ...)                                          \
  do {                                                                         \
    char path[] = TMP_TEMPLATE;                                                \
    if (make_file(path, __VA_ARGS__)) {                                        \
      fprintf(stderr, "Failed to create temporary file\n");                    \
      exit(1);                                                                 \
    }                                                                          \
    EXPECT_INT(simplewc_file(path, &st), 0);                                   \
    EXPECT_STATS(st, l, w, b);                                                 \
    unlink(path);                                                              \
  } while (0)

#define EXPECT_FILE_ERROR(name, st, want)                                      \
  expect_file_error(__func__, __LINE__, name, &st, want)

/* Create a file from the template in path, write len bytes of
 * data to it and leave its name in path. path must be a writable
 * copy of TMP_TEMPLATE
 */
int make_file(char *path, const char *data, size_t len);

#endif