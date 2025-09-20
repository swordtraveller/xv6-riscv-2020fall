#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  // example: sleep 10
  // sleep is argv[0]
  // 10 is argv[1]
  int ticks = atoi(argv[1]);
  sleep(ticks);

  exit(0);
}
