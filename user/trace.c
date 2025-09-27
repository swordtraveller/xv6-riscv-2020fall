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
  // trace 32 grep will README
  // trace is argv[0]
  // 32 is argv[1]
  if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
  {
    fprintf(1, "usage: trace <syscall_mask> <command>\nexample: trace 32 grep will README\n");
    exit(0);
  }

  int mask = 0;

  int err = parse_nonneg_int(argv[1], &mask);
  switch (err)
  {
  case 0:
    trace(mask);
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

  fprintf(1, "%s\n", argv[2]);
  fprintf(1, "%s\n", argv[3]);
  fprintf(1, "%s\n", argv[4]);
  // int exec(const char*, char**);
  int result = exec(argv[2], argv + 2);
  fprintf(1, "运行结果%d\n", result);

  exit(0);
}