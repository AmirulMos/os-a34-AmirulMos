#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

static struct mutex lock;
static int counter = 0;

void
worker(void *arg)
{
  int id = thread_self();

  for (int i = 0; i < 3; i++) {
    mutex_lock(&lock);

    int temp = counter;
    thread_yield();
    counter = temp + 1;

    printf("Thread %d: counter = %d\n", id, counter);

    mutex_unlock(&lock);
    thread_yield();
  }
}

int
main(void)
{
  thread_init();

  printf("Main thread: %d\n", thread_self());

  int t1 = thread_create(worker, 0);
  int t2 = thread_create(worker, 0);
  int t3 = thread_create(worker, 0);

  if (t1 < 0 || t2 < 0 || t3 < 0)
    exit(1);

  if (thread_join(t1) != 0 ||
      thread_join(t2) != 0 ||
      thread_join(t3) != 0)
    exit(1);

  printf("Final counter: %d\n", counter);

  if (counter == 9) {
  printf("Mutex test PASS\n");

  int ids[7];

  for (int i = 0; i < 7; i++) {
    ids[i] = thread_create(worker, 0);

    if (ids[i] != i + 1)
      exit(1);
  }

  if (thread_create(worker, 0) != -1)
    exit(1);

  printf("Thread limit PASS\n");

  if (thread_join(0) != -1 ||
      thread_join(-1) != -1 ||
      thread_join(8) != -1)
    exit(1);

  printf("Invalid join PASS\n");

  for (int i = 0; i < 7; i++) {
    if (thread_join(ids[i]) != 0)
      exit(1);
  }

  int reused = thread_create(worker, 0);

  if (reused != 1 || thread_join(reused) != 0)
    exit(1);

  printf("Slot reuse PASS\n");
  printf("ALL TESTS PASSED\n");
  exit(0);
}

  printf("FAIL\n");
  exit(1);
}
