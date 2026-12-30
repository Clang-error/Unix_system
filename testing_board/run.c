#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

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
  char line[] = "ls -l";
  char *args[10];

  split(line, args);

  pid_t pid = fork(); // pid 정보 저장
  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    execvp(args[0], args);
    perror("execvp");
    exit(1);
  }

  if (pid > 0) {
    wait(NULL);
    printf("끝\n");
    return 0;
  }
}
