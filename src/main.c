#define _POSIX_C_SOURCE 200809L /* getopt() */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "simplewc.h"

static void usage(FILE *opt) {
  fprintf(
      opt,
      "Usage: simplewc [-h] FILE...\n"
      "Print the newline, word, and byte counts for each FILE as\n"
      "\"<lines> <words> <bytes> <filename>\" and a total line if multiple\n"
      "files are specified.\n"
      "Options:\n"
      "  -h        Display this help message and exit\n");
}

int main(int argc, char **argv) {
  int opt;

  while ((opt = getopt(argc, argv, "h")) != -1) {
    switch (opt) {
    case 'h':
      usage(stdout);
      return EXIT_SUCCESS;
    default:
      usage(stderr);
      return EXIT_FAILURE;
    }
  }

  if (optind >= argc) {
    fprintf(stderr, "simplewc: missing file operand\n");
    usage(stderr);
    return EXIT_FAILURE;
  }

  if (simplewc((const char **)(argv + optind), argc - optind))
    return EXIT_FAILURE;
  return EXIT_SUCCESS;
}
