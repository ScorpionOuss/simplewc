
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "harness.h"

/* Normal cases */

static void test_single_word_line(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello\n"), &st), 0);
  EXPECT_STATS(st, 1, 1, 6);
}

static void test_several_words_line(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello world foo\n"), &st), 0);
  EXPECT_STATS(st, 1, 3, 16);
}

static void test_multiple_lines(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello world\nthis is a test\n"), &st), 0);

  EXPECT_STATS(st, 2, 6, 27);
}

static void test_accumulates_over_lines(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello world\n"), &st), 0);
  EXPECT_INT(simplewc_str(LIT("foo bar baz\n"), &st), 0);

  EXPECT_STATS(st, 2, 5, 24);
}

/* Edge cases: input shape */

static void test_empty(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT(""), &st), 0);
  EXPECT_STATS(st, 0, 0, 0);
}

static void test_no_trailing_newline(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("last line"), &st), 0);
  EXPECT_STATS(st, 0, 2, 9);
}

static void test_single_empty_line(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("\n"), &st), 0);
  EXPECT_STATS(st, 1, 0, 1);
}

static void test_several_new_lines(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("\n\n\n"), &st), 0);
  EXPECT_STATS(st, 3, 0, 3);
}

static void test_whitespace_only(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT(" \t  \n"), &st), 0);
  EXPECT_STATS(st, 1, 0, 5);
}

static void test_leading_and_trailing_repeated_spaces(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("   lead  and    trail   \n"), &st), 0);
  EXPECT_STATS(st, 1, 3, 25);
}

/* Edge cases: byte value */

static void test_all_isspace_separators(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("a b\tc\vd\fe\rf\n"), &st), 0);
  EXPECT_STATS(st, 1, 6, 12);
}

static void test_crlf(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("dos line\r\n"), &st), 0);
  EXPECT_STATS(st, 1, 2, 10);
}

static void test_nul_byte_is_part_of_word(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello\0world\n"), &st), 0);
  EXPECT_STATS(st, 1, 1, 12);
}

static void test_byte_0xff(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hello\xffworld\n"), &st), 0);
  EXPECT_STATS(st, 1, 1, 12);
}

/* Edge cases: len handling*/

static void test_len_zero(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str("ignored\n", 0, &st), 0);
  EXPECT_STATS(st, 0, 0, 0);
}

static void test_len_shorter_than_string(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str("hello world\n", 5, &st), 0);
  EXPECT_STATS(st, 0, 1, 5);
}

static void test_large_buffer(void) {
  fileStats st = {0};
  char *buf = malloc(1000000);
  if (!buf) {
    fprintf(stderr, "Failed to allocate memory for test_large_buffer\n");
    exit(1);
  }
  for (int i = 0; i < 1000000; i++) {
    buf[i] = 'a';
  }

  EXPECT_INT(simplewc_str(buf, 1000000, &st), 0);
  EXPECT_STATS(st, 0, 1, 1000000);

  free(buf);
}

/* Contract: word splitting across calls */

static void test_word_split_across_calls_counts_twice(void) {
  fileStats st = {0};

  EXPECT_INT(simplewc_str(LIT("hel"), &st), 0);
  EXPECT_INT(simplewc_str(LIT("lo\n"), &st), 0);
  EXPECT_STATS(st, 1, 2, 6);
}

/* Error cases*/

static void test_null_stats(void) {

  EXPECT_INT(simplewc_str(LIT("hello world\n"), NULL), -EINVAL);
}

static void test_null_buffer_with_nonzero_length(void) {
  fileStats st = {.lines = 1, .words = 2, .bytes = 3};

  EXPECT_INT(simplewc_str(NULL, 4, &st), -EINVAL);
  EXPECT_STATS(st, 1, 2, 3);
}

static void test_null_buf_zero_len(void) {
  fileStats st = {.lines = 1, .words = 2, .bytes = 3};

  EXPECT_INT(simplewc_str(NULL, 0, &st), 0);
  EXPECT_STATS(st, 1, 2, 3);
}

void run_str_tests(void) {
  test_single_word_line();
  test_several_words_line();
  test_multiple_lines();
  test_accumulates_over_lines();

  test_empty();
  test_single_empty_line();
  test_no_trailing_newline();
  test_several_new_lines();
  test_whitespace_only();
  test_leading_and_trailing_repeated_spaces();
  test_all_isspace_separators();
  test_crlf();
  test_len_zero();
  test_len_shorter_than_string();
  test_large_buffer();
  test_word_split_across_calls_counts_twice();
  test_null_stats();
  test_null_buffer_with_nonzero_length();
  test_null_buf_zero_len();
  test_nul_byte_is_part_of_word();
  test_byte_0xff();
}

int main(void) {
  run_str_tests();

  fprintf(stderr, "\nChecks: %d, Failures: %d\n", checks, failures);

  return failures != 0;
}
