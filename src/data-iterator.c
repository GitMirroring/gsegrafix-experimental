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
  const char *filename;
  FILE *fp;
  struct datum current_sample;
  bool eof;


  const struct datum *data;
  int ndata;
  int i;
};


struct sample_iterator *
it_clone (const struct sample_iterator *in)
{
  if (in == NULL)
    return NULL;
  struct sample_iterator *it = xmalloc (sizeof *it);

  memcpy (it, in, sizeof *it);

  if (in->filename)
    {
      it->filename = strdup (in->filename);
      it->fp = fopen (it->filename, "r");
      it->eof = !it->fp;

      if (!it->eof)
	{
	  off_t posn = ftello (in->fp);
	  fseeko (it->fp, posn, SEEK_SET);
	}
    }
    
  return it;
}

struct sample_iterator *
it_create_from_data (const struct datum *data, int ndata)
{
  struct sample_iterator *it = xzalloc (sizeof *it);
  it->data = data;
  it->ndata = ndata;
  it->i = 0;
  return it;
}



struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xzalloc (sizeof *it);
  it->filename = strdup (plot->filename);
  it->fp = fopen (plot->filename, "r");
  it->eof = !it->fp;
  return it;
}


struct sample_iterator *
it_create_with_segment (const struct plot_parameters *plot, int segment)
{
  if (segment > 0)
    return NULL;
  
  struct sample_iterator *it = xzalloc (sizeof *it);
  it->filename = strdup (plot->filename);
  it->fp = fopen (plot->filename, "r");
  it->eof = !it->fp;
  return it;
}

void
it_destroy (struct sample_iterator *it)
{
  return;
  
  if (it == NULL)
    return;

  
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
  if (it->data)
    {
      return it->i > it->ndata;
    }
  return !it->fp || it->eof || feof (it->fp);
}

void
it_next (struct sample_iterator *it)
{
  if (it->data)
    {
      it->current_sample = it->data[it->i];
      it->i++;
    }
  else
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
  it->seg = -1;
  return it;
}

struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct sample_iterator *it = xmalloc (sizeof *it);
  it->data = plot->samples;
  it->ndata = plot->ndata;
  it->i = 0;
  it->seg = -1;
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

struct sample_iterator *
it_create_segmented (const struct plot_parameters *plot)
{
  return it_create_with_segment (plot, 0);
}

struct sample_iterator *
it_next_segment (struct sample_iterator *in)
{
  struct sample_iterator *it = NULL;
  if (in->seg != -1)
    it = it_create_with_segment (in->plot, in->seg + 1);

  it_destroy (in);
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

#endif
