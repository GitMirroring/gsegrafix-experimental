#include <stdio.h>
#include "data-iterator.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void
shipout (FILE *fp, const struct datum *d)
{
  fprintf (fp, "%lf %lf %lf\n", d->x, d->y, d->z);
}


bool
merge_pair (const char *f0, const char *f1, const char *output)
{
  printf ("Merging %s and %s into %s\n", f0, f1, output);
  struct sample_iterator *i0 = it_create_from_file (f0, "%lf %lf %lf", 3);
  if (!i0)
    {
      printf ("%s not created\n", f0);
      return false;
    }
  
  struct sample_iterator *i1 = it_create_from_file (f1, "%lf %lf %lf", 3);
  if (!i1)
    {
      printf ("%s Not created\n", f1);
      return false;
    }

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
  return true;
}


char *files[] =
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
  };

/* Merge the *N files whose names are in the array IN,
   into (*N + 1) / 2 files.  These names of these files
   will be placed in OUT */
bool
merge_step (char ***in, int *n)
{
  int x = 0;
  int i = 0;
  char **out = calloc ((*n + 1) / 2 , sizeof (char *));
  for (i = 0; i < *n - 1; i+=2)
    {
      out[x] = strdup ("/tmp/outXXXXXX");
      out[x] = mktemp (out[x]);
      if (!merge_pair ((*in)[i], (*in)[i+1], out[x]))
	return false;
      ++x;
    }

  for (int j = 0; j < x * 2; ++j)
    {
      unlink ((*in)[j]);
    }

  if (x < *n - 1)
    {
      out[x++] = strdup ((*in)[i]);
    }

  for (i = 0; i < *n; ++i)
    {
      free ((*in)[i]);
    }
  free (*in);
  
  *in = out;
  
  *n = x;
  return true;
}

static void
merge (char **inputs, int *n)
{
  while (*n > 1)
    {
      if (! merge_step (&inputs, n))
	{
	  printf ("Merge failed\n");
	  break;
	}
    }

  printf ("Files left: %d\n", *n);
  for (int i = 0; i < *n ; ++i)
    printf ("%s\n", inputs[i]);
}


int
main (int argc, char **argv)
{
  int n = 9;

  char **ff = calloc (n, sizeof (char *));
  for (int i = 0; i < n; ++i)
    ff[i] = strdup (files[i]);
    
  merge (ff, &n);

  
  
  return 0;
}
