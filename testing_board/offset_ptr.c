#include <stddef.h>
#include <stdio.h>

struct C {
  double b;
  short s;
  char a;
};

int main(void) {
  struct C x = {.b = 3.5, .s = 7, .a = 'A'};
  struct C *p = &x;

  char *base = (char *)&x;
  short *sp = (short *)(base + 8);

  printf("%d\n", *sp);
  *sp = 99;
  printf("%d\n", x.s);
  printf("%ld\n", (long)((char *)(p + 1) - (char *)p));
  return 0;
}
