#include <stdio.h>

void print_bits(unsigned char x) {
  for (int i = 7; i >= 0; i--) {
    putchar((x >> i) & 1 ? '1' : '0');
    if (i == 4) {
      putchar(' ');
    }
  }
  putchar('\n');
}

int main(void) {
  unsigned char a = 0x5A, b = 0x0F;

  printf("a     :");
  print_bits(a);
  printf("b     :");
  print_bits(b);
  printf("a & b :");
  print_bits(a & b);
  printf("a | b :");
  print_bits(a | b);
  printf("a ^ b :");
  print_bits(a ^ b);
  printf("~a    :");
  print_bits(~a);
  printf("a<<1  :");
  print_bits(a << 1);
  printf("a>>1  :");
  print_bits(a >> 1);

  return 0;
}
