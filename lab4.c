#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#pragma pack(push, 1)
struct header {
  uint64_t size;
  struct header *next;
};
#pragma pack(pop)

struct data {
  uint64_t size;
};

void write_str(int fd, char *s) {
  size_t n = 0;
  while (s[n] != '\0')
    n++;
  write(fd, s, n);
}
void print_out(char *format, void *data, size_t data_size) {
  char buf[128];
  ssize_t length;
  if (data_size == sizeof(uint64_t)) {
    length = snprintf(buf, 128, format, *(uint64_t *)data);
  } else {
    length = snprintf(buf, 128, format, *(void **)data);
  }

  if (length < 0) {
    write_str(STDERR_FILENO, "snprintf fail\n");
    return;
  }
  write(STDOUT_FILENO, buf, (size_t)length);
}
int main(void) {

  void *currentHeap = sbrk(256);
  printf("%p\n", currentHeap);
  void *nextHeap = sbrk(0);
  printf("%p\n", nextHeap);

  struct header *h1 = (struct header *)currentHeap;
  h1->size = 128;
  h1->next = NULL;
  struct header *h2 = (struct header *)((char *)currentHeap + 128);
  h2->size = 128;
  h2->next = h1;
  unsigned char *d1 = (unsigned char *)h1 + sizeof(struct header);
  unsigned char *d2 = (unsigned char *)h2 + sizeof(struct header);
  size_t data_bytes = 128 - sizeof(struct header);
  for (int i = 0; i < data_bytes; i++)
    d1[i] = 0;
  for (int i = 0; i < data_bytes; i++)
    d2[i] = 0;
  void *p;
  p = (void *)h1;
  print_out("first block: %p\n", &p, sizeof(p));
  p = (void *)h2;
  print_out("second block:  %p\n", &p, sizeof(p));
  uint64_t u;
  u = h1->size;
  print_out("first block size:  %lu\n", &u, sizeof(u));
  p = (void *)h1->next;
  print_out("first block next:  %lu\n", &u, sizeof(p));
  u = h2->size;
  print_out("second block size: %lu\n", &u, sizeof(u));
  p = (void *)h2->next;
  print_out("second block next: %lu\n", &u, sizeof(p));
  for (int i = 0; i < data_bytes; i++) {
    u = (uint64_t)d2[i];
    print_out("%lu\n", &u, sizeof(u));
  }
  return 0;
}
