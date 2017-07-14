#include <stdbool.h>

#include "data-iterator.h"
#include "gsegraf.h"

#include "Misc.h"
#include <stdlib.h>

struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = plot->samples;
  it->ndata = plot->ndata;
  return it;
}

void
it_destroy (struct sample_iterator *it)
{
  free (it);
}

void
it_begin (struct sample_iterator *it)
{
  it->i = 0;
}

void
it_advance_to (struct sample_iterator *it, int i)
{
  g_assert (it->i <= i);
  it->i = i;
}



bool
it_last (const struct sample_iterator *it)
{
  return it->i >= it->ndata;
}

void
it_next (struct sample_iterator *it)
{
  it->i++;
}


const struct datum *
it_get (const struct sample_iterator *it)
{
  return it->data + it->i;
}
