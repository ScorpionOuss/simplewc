#include <inttypes.h>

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
