#define _POSIX_C_SOURCE 200809L /* mkstemp() */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include "harness.h"

/* Valid files*/

static void test_file_normal(void) {
  fileStats st = {0};
  EXPECT_FILE(st, 2, 5, 24, LIT("hello world\nfoo bar baz\n"));
}

static void test_file_empty(void) {
  fileStats st = {0};
  EXPECT_FILE(st, 0, 0, 0, LIT(""));
}

static void test_file_no_trailing_newline(void) {
  fileStats st = {0};
  EXPECT_FILE(st, 1, 3, 13, LIT("one\nlast line"));
}

static void test_file_nul_bytes(void) {
  fileStats st = {0};
  EXPECT_FILE(st, 2, 3, 11, LIT("ab\0cd ef\n\0\n"));
}

static void test_file_long_lines(void) {
  const size_t words = 1000000;
  fileStats st = {0};

  char *buf;

  buf = malloc(words * 2);
  if (!buf) {
    fprintf(stderr, "Failed to allocate memory for test_file_long_lines\n");
    exit(1);
  }
  for (size_t i = 0; i < words; i++) {
    buf[i * 2] = 'a';
    buf[i * 2 + 1] = ' ';
  }
  buf[words * 2 - 1] = '\n';

  EXPECT_FILE(st, 1, words, words * 2, buf, words * 2);
  free(buf);
}

static void test_file_accumulates(void) {
  fileStats st = {0};
  EXPECT_FILE(st, 1, 2, 4, LIT("a b\n"));
  EXPECT_FILE(st, 4, 5, 10, LIT("c\nd\ne\n"));
}

/* Invalid parameters and  unreadable files */

static void test_file_null_filename(void) {
  fileStats st = {0};
  EXPECT_FILE_ERROR(NULL, st, -EINVAL);
}

static void test_file_missing(void) {
  fileStats st = {0};
  // assuming it doesn't exist in current directory.
  // Create a tmp directory for a proper check
  EXPECT_FILE_ERROR("nonexistent_file.txt", st, -ENOENT);
}

static void test_file_directory(void) {
  fileStats st = {0};
  char dir[] = "/tmp/simplewc_test.XXXXXX";

  if (!mkdtemp(dir)) {
    fprintf(stderr, "Failed to create temporary directory\n");
    exit(1);
  }

  EXPECT_FILE_ERROR(dir, st, -EISDIR);
  rmdir(dir);
}

static void test_file_no_read_permission(void) {
  fileStats st = {0};
  char path[] = TMP_TEMPLATE;

  // Assuming not-running as root. Add a "geteuid() == 0" check
  if (make_file(path, LIT("secret\n")) || chmod(path, 0000)) {
    fprintf(stderr, "Failed to create temporary file\n");
    exit(1);
  }

  EXPECT_FILE_ERROR(path, st, -EACCES);
  unlink(path);
}

int main(void) {
  test_file_normal();
  test_file_empty();
  test_file_no_trailing_newline();
  test_file_nul_bytes();
  test_file_long_lines();
  test_file_accumulates();
  test_file_null_filename();
  test_file_missing();
  test_file_directory();
  test_file_no_read_permission();

  fprintf(stderr, "\nChecks: %d, Failures: %d\n", checks, failures);

  return failures != 0;
}