#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  (void) argc;
  (void) argv;

  printf("Memory size before malloc: %d bytes\n", memsize());

  void *arr = malloc(20 * 1024);

  if (arr == 0) {
    printf("malloc failed\n");
    exit(1);
  }

  printf("Memory size after malloc: %d bytes\n", memsize());

  free(arr);

  printf("Memory size after free: %d bytes\n", memsize());

  exit(0);
}