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

#endif

struct my_sample_iterator
{
  struct sample_iterator base;
  const struct datum *data;
  int ndata;
  int i;
  int seg;
  const struct plot_parameters *plot;
};





static struct sample_iterator *my_create_with_segment (const struct plot_parameters *plot, int segment);

void
my_destroy (struct sample_iterator *it)
{
  free (it);
}

struct sample_iterator *
my_next_segment (struct sample_iterator *in_)
{
  struct my_sample_iterator *in = (struct my_sample_iterator *) in_;
  struct sample_iterator *it = NULL;
  if (in->seg != -1)
    it = my_create_with_segment (in->plot, in->seg + 1);

  it_destroy (in_);
  return it;
}

struct sample_iterator *
my_clone (const struct sample_iterator *in)
{
  if (in == NULL)
    return NULL;
  struct my_sample_iterator *it = xzalloc (sizeof *it);

  memcpy (it, in, sizeof *it);
  return (struct sample_iterator *) it;
}

bool
my_last (const struct sample_iterator *it_)
{
  const struct my_sample_iterator *it = (const struct my_sample_iterator *) it_;
  return it->i >= it->ndata;
}

void
my_next (struct sample_iterator *it_)
{
  struct my_sample_iterator *it = (struct my_sample_iterator *) it_;
  it->i++;
}

const struct datum *
my_get (const struct sample_iterator *it_)
{
  const struct my_sample_iterator *it = (const struct my_sample_iterator *) it_;
  
  if (it_last (it_))
    return NULL;
  return it->data + it->i;
}






struct sample_iterator *
it_create (const struct plot_parameters *plot)
{
  struct my_sample_iterator *it = xzalloc (sizeof *it);
  it->base.clone = my_clone;
  it->base.next_segment = my_next_segment;
  it->base.destroy = my_destroy;
  it->base.last = my_last;
  it->base.next = my_next;
  it->base.get = my_get;

  it->data = plot->samples;
  it->ndata = plot->ndata;
  it->i = 0;
  it->seg = -1;
  it->plot = plot;
  return (struct sample_iterator *) it;
}



struct sample_iterator *
it_create_segmented (const struct plot_parameters *plot)
{
  return my_create_with_segment (plot, 0);
}


static struct sample_iterator *
my_create_with_segment (const struct plot_parameters *plot, int segment)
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
  
  struct my_sample_iterator *it = xzalloc (sizeof *it);
  it->base.clone = my_clone;
  it->base.next_segment = my_next_segment;
  it->base.destroy = my_destroy;
  it->base.last = my_last;
  it->base.next = my_next;
  it->base.get = my_get;

  int offset = (segment > 0) ? plot->nlinebreak[segment - 1] : 0;
  it->data = plot->samples + offset;

  if (segment >= plot->nlinebreaks)
    it->ndata = plot->ndata - offset;
  else
    it->ndata = plot->nlinebreak[segment] - offset;
  it->i = 0;
  it->seg = segment;
  it->plot = plot;
  return (struct sample_iterator *) it;
}





struct mem_sample_iterator
{
  struct sample_iterator base;
  const struct datum *data;
  int ndata;
  int i;
};


void
mem_destroy (struct sample_iterator *it)
{
  free (it);
}

struct sample_iterator *
mem_next_segment (struct sample_iterator *in_)
{
  it_destroy (in_);
  return NULL;
}

struct sample_iterator *
mem_clone (const struct sample_iterator *in)
{
  if (in == NULL)
    return NULL;
  struct mem_sample_iterator *it = xzalloc (sizeof *it);

  memcpy (it, in, sizeof *it);
  return (struct sample_iterator *) it;
}

bool
mem_last (const struct sample_iterator *it_)
{
  const struct mem_sample_iterator *it = (const struct mem_sample_iterator *) it_;
  return it->i >= it->ndata;
}

void
mem_next (struct sample_iterator *it_)
{
  struct mem_sample_iterator *it = (struct mem_sample_iterator *) it_;
  it->i++;
}

const struct datum *
mem_get (const struct sample_iterator *it_)
{
  const struct mem_sample_iterator *it = (const struct mem_sample_iterator *) it_;
  
  if (it_last (it_))
    return NULL;
  return it->data + it->i;
}


struct sample_iterator *
it_create_from_data (const struct datum *data, int ndata)
{
  struct mem_sample_iterator *it = xzalloc (sizeof *it);
  it->base.clone = mem_clone;
  it->base.next_segment = mem_next_segment;
  it->base.destroy = mem_destroy;
  it->base.last = mem_last;
  it->base.next = mem_next;
  it->base.get = mem_get;

  it->data = data;
  it->ndata = ndata;
  it->i = 0;
  return (struct sample_iterator *) it;
}
