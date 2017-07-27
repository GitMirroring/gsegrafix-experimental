#include <stdio.h>
#include "data-iterator.h"
#include "data.h"
#include <stdlib.h>

void
shipout (const struct datum *d)
{
  printf ("%lf %lf %lf\n", d->x, d->y, d->z);
}

int
main ()
{
  int i;

  struct sample_iterator *i0 = it_create_from_file ("myfile", "%lf %lf %lf", 3);
  struct sample_iterator *i1 = it_create_from_file ("myotherfile", "%lf %lf %lf", 3);

  int n = 0;
  while (1)
    {
      const struct datum *s0 = it_get (i0);
      const struct datum *s1 = it_get (i1);

      if (s1 && s0)
	{
	  if (s0->x < s1->x)
	    {
	      shipout (s0);
	      it_next (i0);
	    }
	  else
	    {
	      shipout (s1);
	      it_next (i1);
	    }
	}
      else if (s1)
	{
	  shipout (s1);
	  it_next (i1);
	}
      else if (s0)
	{
	  shipout (s0);
	  it_next (i0);
	}
      else
	break;
    }
  it_destroy (i0);
  it_destroy (i1);
}
