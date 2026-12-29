#include <stdio.h>

void print_args(char **av) {
  while (*av != NULL) {
    printf("%s\n", *av);
    av++;
  }
}

int main(void) {
  char *args[] = {"ls", "-l", "/tmp", NULL};

  print_args(args);
  printf("%zu\n", sizeof(args));      /* args의 배열 사이즈 11 바이트*/
  printf("%c\n", args[1][1]);         /* l*/
  printf("%c\n", *(*(args + 2) + 1)); /* t ?*/
  printf("%s\n", args[0]);            /* ls*/
  return 0;
}
