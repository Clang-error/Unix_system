#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
  struct stat sb; /* 파일 정보를 담을 빈 상자 */

  if (argc != 2) { /* 1. 인자 검사 */
                   // 인자가 2개보다 적게들어오거나 더 들어왔으면
    fprintf(stderr, "Usage: %s file\n", argv[0]);
    return 1;
  }
  if (stat(argv[1], &sb) == -1) { /* 2. 상자에 정보 채우기 */
    perror("stat");
    return 1;
  }

  /* 3. 소유자 */
  putchar(sb.st_mode & S_IRUSR ? 'r' : '-');
  putchar(sb.st_mode & S_IWUSR ? 'w' : '-');
  putchar(sb.st_mode & S_IXUSR ? 'x' : '-');
  putchar(sb.st_mode & S_IRGRP ? 'r' : '-');
  putchar(sb.st_mode & S_IWGRP ? 'w' : '-');
  putchar(sb.st_mode & S_IXGRP ? 'x' : '-');
  putchar(sb.st_mode & S_IROTH ? 'r' : '-');
  putchar(sb.st_mode & S_IWOTH ? 'w' : '-');
  putchar(sb.st_mode & S_IXOTH ? 'x' : '-');

  putchar('\n'); /* 4. 줄바꿈 */
  return 0;
}
