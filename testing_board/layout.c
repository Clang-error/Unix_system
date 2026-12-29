#include <stddef.h>
#include <stdio.h>

struct C {
  double b;
  short s;
  char a;
};

int main(void) {
  printf("a: %zu\n", offsetof(struct C, a));
  printf("b: %zu\n", offsetof(struct C, b));
  printf("s: %zu\n", offsetof(struct C, s));
  printf("sizeof %zu\n", sizeof(struct C));

  return 0;
}
