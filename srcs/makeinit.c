#include <asm-generic/errno-base.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

void createmakefile(char *source, char *dest) {
  FILE *src, *dst;
  char ch;

  src = fopen(source, "rb");
  if (src == NULL) {
    perror("retard bad path for makefile");
    exit(EXIT_FAILURE);
  }
  dst = fopen(dest, "wb");
  if (dst == NULL) {
    perror("destination error :thumbsdown:");
    fclose(src);
    exit(EXIT_FAILURE);
  }

  while ((ch = fgetc(src)) != EOF) {
    fputc(ch, dst);
  }
  printf("makefile copied :thumbsup:\n");
  fclose(src);
  fclose(dst);
}

int main(int argc, char *argv[]) {
  if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
    printf("Usage format: makeinit <path>\n options = -h || --help\n");
  } else if (argc == 2) {
    char *dirpath = argv[1];
    mode_t perms = S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH;

    if (mkdir(dirpath, perms) == -1) {
      if (errno == EEXIST) {
        fprintf(stderr, "directory %s already exists\n", dirpath);
      } else {
        fprintf(stderr, "failed to create directory at %s: %s\n", dirpath,
                strerror(errno));
      }
    } else {
      char srcbuf[28];
      sprintf(srcbuf, "%s%s", dirpath, "srcs");
      char binbuf[28];
      sprintf(binbuf, "%s%s", dirpath, "bins");
      char asmbuf[28];
      sprintf(asmbuf, "%s%s", dirpath, "asms");

      mkdirat(AT_FDCWD, srcbuf, perms);
      mkdirat(AT_FDCWD, binbuf, perms);
      mkdirat(AT_FDCWD, asmbuf, perms);
      createmakefile("/home/haraku/harakdev/Makefile",
                     strcat(dirpath, "Makefile"));
      printf("successfully created dirs at %s\n", dirpath);
    }

  } else {
    printf("invalid input");
    return -1;
  }
}
