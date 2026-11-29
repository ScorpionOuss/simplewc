#include <stdbool.h>
#include <stdint.h>

typedef struct fileStats {
  uint64_t lines;
  uint64_t words;
  uint64_t bytes;
} fileStats;

/*
 * Adds the count of lines, words, and bytes in a string.
 * The provided string must not finish in the middle of a word.
 * i.e a word must not span two invocations.
 *
 * Returns 0 on success, or a negative error code.
 */
int simplewc_str(const char *str, size_t len, fileStats *stats);

/*
 * Reads a file and adds the count of lines, words, and bytes.
 *
 * Returns 0 on success, or a negative error code.
 */
int simplewc_file(const char *path, fileStats *stats);

/* Counts each of the fileCount files in fileNames and print its
 * statistics to stdout. Returns 0 on success, or a negative error code.
 */
int simplewc(const char **fileNames, int fileCount);