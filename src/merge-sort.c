#include <stdio.h>
#include "data-iterator.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

void
shipout (FILE *fp, const struct datum *d)
{
  fprintf (fp, "%lf %lf %lf\n", d->x, d->y, d->z);
}


bool
merge_step (const char *f0, const char *f1, const char *output)
{
  struct sample_iterator *i0 = it_create_from_file (f0, "%lf %lf %lf", 3);
  if (!i0)
    return false;
  
  struct sample_iterator *i1 = it_create_from_file (f1, "%lf %lf %lf", 3);
  if (!i1)
    return false;

  FILE *fp = fopen (output, "w+");
  if (! fp)
    return false;
  
  for (;;)
    {
      const struct datum *s0 = it_get (i0);
      const struct datum *s1 = it_get (i1);

      if (s1 && s0)
	{
	  if (s0->x < s1->x)
	    {
	      shipout (fp, s0);
	      it_next (i0);
	    }
	  else
	    {
	      shipout (fp, s1);
	      it_next (i1);
	    }
	}
      else if (s1)
	{
	  shipout (fp, s1);
	  it_next (i1);
	}
      else if (s0)
	{
	  shipout (fp, s0);
	  it_next (i0);
	}
      else
	break;
    }
  it_destroy (i0);
  it_destroy (i1);

  fclose (fp);
}


const char *files[] =
  {
    "file11",
    "file10",
    "file9",
    "file8",
    "file7",
    "file6",
    "file5",
    "file4",
    "file3",
    NULL
  };


void
merge_era (const char **in, int *n, char **out)
{
  int x = 0;
  int i = 0;
  for (i = 0; in[i+1]; i+=2)
    {
      if (files[i] == NULL)
	break;

      out[x] = strdup ("/tmp/outXXXXXX");
      out[x] = mktemp (out[x]);
      merge_step (in[i], in[i+1], out[x]);
      ++x;
    }
  if (in[i] != NULL)
    {
      out[x] = strdup (in[i]);
    }
  *n = x;
}

int
main (int argc, char **argv)
{
  int n = 9;
  
  char **outs = calloc (n / 2 + 1, sizeof (char *));
  merge_era (files, &n, outs);
  for (int i = 0; i < n ; ++i)
    printf ("%s\n", outs[i]);
    
  

  
  /* merge_step ("file6", "file5", "file2"); */
  /* merge_step ("file4", "file3", "file1"); */
  /* merge_step ("file2", "file1", "file0"); */
  
  return 0;
}
