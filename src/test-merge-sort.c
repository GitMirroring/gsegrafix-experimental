#include "merge-sort.h"
#include <stdio.h>
#include <stdlib.h>

int
main (int argc, char **argv)
{
  char *ret = merge_sort (argv[1], "%lf", 1);
  printf ("Sorted file is %s\n", ret);
  free (ret);
  return 0;
}

