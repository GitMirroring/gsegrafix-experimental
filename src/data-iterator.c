#include <stdbool.h>

#include "data-iterator.h"
#include "gsegraf.h"

#include "Misc.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>

#if 0

struct sample_iterator
{
  FILE *fp;
  struct datum current_sample;
  bool eof;
};

struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xzalloc (sizeof *it);
  it->fp = fopen (plot->filename, "r");
  it->eof = !it->fp;
  return it;
}

void
it_destroy (struct sample_iterator *it)
{
  fclose (it->fp);
  free (it);
}

void
it_advance_to (struct sample_iterator *it, int i)
{
  g_assert_not_reached ();
}

bool
it_last (const struct sample_iterator *it)
{
  return !it->fp || it->eof || feof (it->fp);
}

void
it_next (struct sample_iterator *it)
{
  it->eof =
    (2 != fscanf (it->fp, "%lf %lf", &it->current_sample.x, &it->current_sample.y));
}


const struct datum  *
it_get (const struct sample_iterator *it)
{
  return &it->current_sample;
}

#else

struct sample_iterator
{
  const struct datum *data;
  int ndata;
  int i;
  int seg;
  const struct plot_parameters *plot;
};

struct sample_iterator *
it_create_from_data (const struct datum *data, int ndata)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = data;
  it->ndata = ndata;
  it->i = 0;
  it->plot = NULL;
  return it;
}

struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = plot->samples;
  it->ndata = plot->ndata;
  it->i = 0;
  it->seg = 0;
  it->plot = plot;
  return it;
}

struct sample_iterator *
it_create_with_segment (const struct plot_parameters *plot, int segment)
{
  if (plot->nlinebreak == NULL)
    {
      if (segment > 0)
	return NULL;
      g_assert (segment == 0);
      g_assert (plot->nlinebreaks == 0);
      return it_create (plot);
    }

  if (segment > plot->nlinebreaks)
    return NULL;
  
  struct sample_iterator *it = xmalloc (sizeof *it);

  int offset = (segment > 0) ? plot->nlinebreak[segment - 1] : 0;
  it->data = plot->samples + offset;

  if (segment >= plot->nlinebreaks)
    it->ndata = plot->ndata - offset;
  else
    it->ndata = plot->nlinebreak[segment] - offset;
  it->i = 0;
  it->seg = segment;
  it->plot = plot;
  return it;
}

/* Create an iterator which iterates the range [ifrom, ito] */
struct sample_iterator *
it_create_subiterator (const struct sample_iterator *ifrom,
		       const struct sample_iterator *ito) 
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  assert (ifrom->data == ito->data);
  assert (ifrom->i <= ito->i);
  it->data = ifrom->data + ifrom->i;
  it->i = 0;
  it->ndata = ito->i - ifrom->i + 1;

  g_assert_not_reached ();
  
  return it;
}


struct sample_iterator *
it_clone (const struct sample_iterator *in)
{
  if (in == NULL)
    return NULL;
  struct sample_iterator *it = xmalloc (sizeof *it);

  memcpy (it, in, sizeof *it);
  return it;
}

void
it_destroy (struct sample_iterator *it)
{
  free (it);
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
  if (it_last (it))
    return NULL;
  return it->data + it->i;
}

bool
it_leads (const struct sample_iterator *i1, const struct sample_iterator *i2)
{
  if (i1 == NULL)
    return false;

  if (i2 == NULL)
    return true;

  assert (i1->data == i2->data);
  return i1->i > i2->i;
}


#endif
