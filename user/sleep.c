#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include <limits.h>

static int
is_digit(char c)
{
  return c >= '0' && c <= '9';
}

int
parse_nonneg_int(const char *input, int *output)
{
  // !input => input == 0 => input == NULL
  // !*input => *input == '\0'
  if (!input || !*input)
  {
    return -1;
  }

  long value = 0;
  for (const char *c = input; *c; c++) { // *c => *c != '\0'
    if (!is_digit(*c))
    {
      return -1;
    }
    value = value * 10 + (*c - '0');

    if (value > INT_MAX)
    {
      return -2;
    }
  }
  *output = value;

  return 0;
}

int
main(int argc, char *argv[])
{
  // sleep is argv[0]
  // 10 is argv[1]
  int ticks = 0;

  if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
  {
    fprintf(1, "usage: sleep <ticks>\nexample: sleep 10\n");
    exit(0);
  }

  int err = parse_nonneg_int(argv[1], &ticks);
  switch (err)
  {
  case 0:
    sleep(ticks);
    exit(0);
    break;
  case -2:
    fprintf(2, "参数%s溢出\n", argv[1]);
    exit(1);
    break;
  default:
    fprintf(2, "参数%s非法\n", argv[1]);
    exit(1);
    break;
  }
}
