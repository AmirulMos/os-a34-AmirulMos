#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

int
main(void)
{
  struct vmstat before, after, touched;

  vmstat(&before);

  char *p = sbrklazy(8192);

  if (p == (char *)-1) {
    printf("Allocation failed\n");
    exit(1);
  }

  vmstat(&after);

  p[0] = 'A';
  p[4096] = 'B';

  vmstat(&touched);

  printf("Before: resident=%lu lazy=%lu\n",
         before.resident, before.lazy);

  printf("After allocation: resident=%lu lazy=%lu\n",
         after.resident, after.lazy);

  printf("After touching: resident=%lu lazy=%lu\n",
         touched.resident, touched.lazy);

  if (after.lazy == before.lazy + 2 &&
      touched.resident == before.resident + 2 &&
      touched.lazy == before.lazy) {
    printf("PASS\n");
    exit(0);
  }

  printf("FAIL\n");
  exit(1);
}
