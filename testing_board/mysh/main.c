#include "split.h"
#include <_stdio.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  char *home_dir = getenv("HOME");
  char line[100];

  int last = 0; // 이거위로 안올려두면 매번 초기화해서 종료값을 알 수 없음
  while (1) {

    printf("mysh> ");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL)
      break;
    char *q = line;
    while (*q != '\0') {
      if (*q == '\n')
        *q = '\0';
      // else if (*q == '~') // 아직구현못함
      //   home_flag = true;
      else
        q++;
    }

    char *args[10];

    split(line, args);
    if (args[0] == NULL)
      continue;

    if (strcmp(args[0], "exit") == 0)
      break;

    if (strcmp(args[0], "cd") == 0) {
      if (args[1] == NULL)
        fprintf(stderr, "경로가 필요합니다\n");
      else if (strcmp(args[1], "~") == 0) { // 이거 여기서 처리하면안됨
        if (chdir(home_dir) == -1) {
          perror("cd");
          last = 1;
        }
      } else if (chdir(args[1]) == -1) {
        perror("cd");
        last = 1;
      } else {
        last = 0;
      }
      continue;
    }

    char num[12];
    snprintf(num, sizeof(num), "%d", last);
    for (int i = 0; args[i] != NULL; i++) {
      if (strcmp(args[i], "$?") == 0)
        args[i] = num;
    }

    char *outfile = NULL;
    bool append = false;
    for (int i = 0; args[i] != NULL; i++) {
      if (strcmp(args[i], ">") == 0 || (strcmp(args[i], ">>")) == 0) {
        if (strcmp(args[i], ">>") == 0)
          append = true;
        outfile = args[i + 1];
        args[i] = NULL;
        break;
      }
    }

    pid_t pid = fork(); // pid 정보 저장
    if (pid == -1) {
      perror("fork");
      return 1;
    }

    if (pid == 0) {
      if (outfile != NULL) {
        int flags = O_WRONLY | O_CREAT;
        if (append) {
          flags |= O_APPEND;
        } else
          flags |= O_TRUNC;

        int fd = open(outfile, flags, 0644);
        if (fd == -1) {
          perror("open");
          exit(1);
        }
        dup2(fd, 1);
        close(fd);
      }

      execvp(args[0], args);
      perror("execvp");
      exit(127);
    }

    if (pid > 0) {
      int status;
      wait(&status);
      if (WIFEXITED(status)) {
        last = WEXITSTATUS(status);
        printf("Exit_code: %d\n", last);
      }
    }
  }
  return 0;
}
