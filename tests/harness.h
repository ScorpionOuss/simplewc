#ifndef HARNESS_H
#define HARNESS_H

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

#define EXPECT_INT(got, want)                                                  \
  expect_int(__func__, __LINE__, #got, (got), (want))

#define EXPECT_STATS(st, l, w, c)                                              \
  expect_stats(__func__, __LINE__, (&st), (l), (w), (c))

#endif