#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#pragma pack(push, 1)
struct header {
  uint64_t size;
  struct header *next;
};
#pragma pack(pop)

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  void *currentBreak = sbrk(0);
  printf("%p\n", currentBreak);

  void *nextBreak = sbrk(0);
  printf("%p\n", nextBreak);

  currentBreak = sbrk(0);
  printf("%p\n", currentBreak);

  nextBreak = sbrk(256);
  printf("%p\n", nextBreak);

  nextBreak = sbrk(0);
  printf("%p\n", nextBreak);

  return 0;
}
