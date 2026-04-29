#include "kernel/types.h"
#include "user/user.h"

void
test_errors(void)
{
  int my_pid = getpid();

  printf("Testing error cases:\n");

  int res1 = co_yield(-1, 5);
  printf("yield to invalid pid returned: %d\n", res1);

  int res2 = co_yield(my_pid, 5);
  printf("yield to self returned: %d\n", res2);

  int child = fork();

  if (child < 0) {
    printf("fork failed in killed test\n");
    return;
  }

  if (child == 0) {
    for (;;) {
      sleep(10);
    }
  }

  kill(child);

  int res3 = co_yield(child, 5);
  printf("yield to killed process returned: %d\n", res3);

  wait(0);

  printf("error tests done\n\n");
}

int
main(int argc, char *argv[])
{
  (void) argc;
  (void) argv;

  test_errors();

  printf("Starting normal co_yield test:\n");

  int parent_pid = getpid();
  int child_pid = fork();

  if (child_pid < 0) {
    printf("fork failed\n");
    exit(1);
  }

  if (child_pid == 0) {
    for (;;) {
      int value = co_yield(parent_pid, 1);

      if (value < 0) {
        exit(0);
      }

      printf("Child received: %d\n", value);
    }
  } else {
    for (int i = 0; i < 5; i++) {
      int value = co_yield(child_pid, 2);
      printf("Parent received: %d\n", value);
    }

    /*
     * Known limitation:
     * With the current direct-switching implementation, terminating the
     * ping-pong pair may trigger panic: release because direct handoff
     * breaks some of xv6's normal scheduler lock assumptions.
     * The course clarification says this behavior is accepted if the
     * handoff works for several iterations.
     */
    kill(child_pid);
    wait(0);

    printf("co_test done\n");
    exit(0);
  }
}