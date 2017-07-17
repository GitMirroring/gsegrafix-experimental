#include <stdbool.h>

#include "data-iterator.h"
#include "gsegraf.h"

#include "Misc.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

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
it_begin (struct sample_iterator *it)
{
  fseek (it->fp, 0, SEEK_SET);
  it_next (it);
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
};

struct sample_iterator *
it_create_from_data (const struct datum *data, int ndata)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = data;
  it->ndata = ndata;
  it->i = 0;
  return it;
}


struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = plot->samples;
  it->ndata = plot->ndata;
  it->i = 0;
  return it;
}


struct sample_iterator *
it_clone (const struct sample_iterator *in)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = in->data;
  it->ndata = in->ndata;
  it->i = in->i;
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

#endif
