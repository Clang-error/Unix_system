#include <stdio.h>

/*문자열이 끝날 때까지 반복한다
공백이면 건너뛴다
공백이 아니면 단어의 시작이니, 주소를 적고 개수를 1 늘린다
단어가 끝날 때까지 앞으로 간다
공백에서 멈췄으면 '\0'으로 바꾸고 한 칸 간다
다 끝나면 마지막 칸에 NULL을 넣는다 */

int split(char *line, char **av) {
  int n = 0;
  char *p = line;
  while (*p != '\0') {
    if (*p == ' ') {
      p++;
      continue;
    }
    av[n] = p;
    n++;
    while (*p != ' ' && *p != '\0')
      p++;

    if (*p == ' ') {
      *p = '\0';
      p++;
    }
  }
  av[n] = NULL;
  return n;
}

int main(void) {
  char line[] = "ls -l   /tmp";
  char *args[10];
  int n = split(line, args);

  printf("n=%d\n", n);
  for (int i = 0; args[i] != NULL; i++)
    printf("[%s]\n", args[i]);
  printf("%s\n", line);
  return 0;
}
