#include "simplewc.h"
#include <stdio.h>

// next word, length of the word, is the separator return to line

int main(void) {
  fileStats stats = {0, 0, 0};
  const char text[] = "Hello, world!\nThis is a test.";
  simplewc_str(text, sizeof(text), &stats);
  printf("Lines: %zu\nWords: %zu\nBytes: %zu\n", stats.lines, stats.words,
         stats.bytes);
  return 0;
}
