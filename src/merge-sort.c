#include <stdio.h>
#include "data-iterator.h"
#include "data.h"
#include <stdlib.h>

struct datum data0[] =
  {
    {1, 1, 3},
    {4, 2, 3},
    {4, 3, 3},
    {13, 4, 3},
  };

struct datum data1[] =
  {
    {3, 5, 3},
    {4, 6, 3},
    {11, 7, 3},
  };


void
shipout (const struct datum *d)
{
  printf ("%lf %lf %lf\n", d->x, d->y, d->z);
}

int
main ()
{
  int i;
  const int ndata0 = sizeof (data0) / sizeof (data0[0]);
  const int ndata1 = sizeof (data1) / sizeof (data1[0]);

  struct sample_iterator *i0 = it_create_from_data (data0, ndata0);
  struct sample_iterator *i1 = it_create_from_data (data1, ndata1);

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
