#include <stdio.h>
#include <sys/_types/_s_ifmt.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
  struct stat sb;
  mode_t mode;

  if (argc != 3) {
    fprintf(stderr, "Usage: %s +|- file\n", argv[0]);
    return 1;
  }
  if (stat(argv[2], &sb) == -1) {
    perror("stat");
    return 1;
  }

  mode = sb.st_mode; /* 지금 권한을 꺼내서 */

  if (argv[1][0] == '+') {
    mode = sb.st_mode | S_IXUSR;
  } else
    mode = sb.st_mode & ~S_IXUSR; // 권한뺴기

  if (chmod(argv[2], mode) == -1) { /* 바꾼 값을 다시 저장 */
    perror("chmod");
    return 1;
  }
  return 0;
}
