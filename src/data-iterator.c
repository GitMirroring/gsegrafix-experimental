/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*
  This file is part of GSEGrafix, a scientific and engineering plotting 
  program.

  Copyright (C) 2017 John Darrington

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <stdbool.h>

#include "data-iterator.h"
#include "gsegraf.h"

#include "Misc.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <errno.h>

#include <math.h>

#if 1

struct file_sample_iterator
{
  struct sample_iterator base;
  
  FILE *fp;
  struct datum current_sample;

  const struct plot_parameters *plot;
  bool end_of_data;
  int dimensions;
  bool segmented;
  char *buffer;
  size_t bufsize;
  int line;
  int records;
  long bytes;
};


void
file_destroy (struct sample_iterator *it_)
{
  //  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, it_);
  struct file_sample_iterator *it = (struct file_sample_iterator *) it_;

  free (it->buffer);
  fclose (it->fp);
  free (it);
}


struct sample_iterator *
file_clone (const struct sample_iterator *in_)
{
  //  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, in_);

  const struct file_sample_iterator *in = (const struct file_sample_iterator *) in_;
  
  if (in == NULL)
    return NULL;


  fpos_t pos;
  if (0 != fgetpos (in->fp, &pos))
    {
      perror ("Clone fgetpos");
      return NULL;
    }

  if (feof (in->fp))
    g_print ("EOF for source\n");

  int fd = fileno (in->fp);
  if (fd < 0)
    return NULL;
  
  struct file_sample_iterator *it = xzalloc (sizeof *it);

  memcpy (it, in, sizeof *it);

  it->buffer = NULL;
  it->bufsize = 0;

  it->fp = fopen (it->plot->filename, "r");
  if (it->fp == NULL)
    {
      perror ("Cannot dup");
      free (it);
      return NULL;
    }

  if (0 != fsetpos (it->fp, &pos))
    {
      perror ("Cannot seek");
      free (it);
      return NULL;
    }
  
  return (struct sample_iterator *) it;
}


bool
file_last (const struct sample_iterator *it_)
{
  //  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, it_); 
  const struct file_sample_iterator *it = (const struct file_sample_iterator *) it_;

  return it->end_of_data || feof (it->fp);
}

void
file_next (struct sample_iterator *it_)
{
  //  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, it_); 
  struct file_sample_iterator *it = (struct file_sample_iterator *) it_;

  struct datum d;

  int len = getline (&it->buffer, &it->bufsize, it->fp);
  if (len < 0)
    return;
  it->line++;
  it->records++;
  it->bytes += len;
  int n = sscanf (it->buffer, it->plot->template, &d.x, &d.y, &d.z);
  if (n > 0)
    {
      double mean = it->bytes / (double) it->records;
      if (fabs (log10 (mean/(double)len)) > 0.2)
	{
	  g_warning ("%s:%d  Line length differs greatly from hitherto average. (%g) (Input error?)\n",
		     it->plot->filename, it->line, mean);
	}
    }
  
  /* In the non-segmented case skip over the * * * line */
  if (n == 0 && ! feof (it->fp) && !it->segmented)
    {
      it->records = 0;
      it->bytes = 0;
      getline (&it->buffer, &it->bufsize, it->fp);
      it->line++;
      n = sscanf (it->buffer, it->plot->template, &d.x, &d.y, &d.z);
    }

  if (n != it->dimensions)
    {
      if (n < it->dimensions)
	{
	  g_warning ("%s:%d Expected %d values but only %d are present.", it->plot->filename, it->line,
		     it->dimensions, n);
	}
      it->end_of_data = true;
    }
  else
    {
      /* Modify data for logarithmic axes */
      if  (it_->context->plot_param.axes_type == AXES_semilogx ||
	   it_->context->plot_param.axes_type == AXES_loglog)
	{
	  if (d.x != 0.0)
	    d.x = log10 (fabs (d.x));
	  else
	    d.x = log10 (DBL_MIN);
	}

      if  (it_->context->plot_param.axes_type == AXES_semilogy ||
	   it_->context->plot_param.axes_type == AXES_loglog)
	{
	  if (d.y != 0.0)
	    d.y = log10 (fabs (d.y));
	  else
	    d.y = log10 (DBL_MIN);
	}

      it->current_sample = d;
    }
}

struct sample_iterator *
file_next_segment (struct sample_iterator *in_)
{
  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, in_); 
  struct file_sample_iterator *in = (struct file_sample_iterator *) in_;

  if (!in->segmented || feof (in->fp))
    {
      it_destroy (in_);
      return NULL;
    }
  
  struct file_sample_iterator *it = (struct file_sample_iterator*) file_clone (in_);
  it->end_of_data = false;
  it->records = 0;
  it->bytes = 0;

  it_next ((struct sample_iterator *) it);
  
  it_destroy (in_);

  return (struct sample_iterator *) it;
}

const struct datum *
file_get (const struct sample_iterator *it_)
{
  //  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, it_); 
  const struct file_sample_iterator *it = (const struct file_sample_iterator *) it_;
  
  if (it_last (it_))
    return NULL;

  return &it->current_sample;
}


struct sample_iterator *
it_create (const struct gse_ctx *context, const struct plot_parameters *plot, bool segmented)
{
  struct file_sample_iterator *it = xzalloc (sizeof *it);
  it->base.context = context;
  g_print ("%s:%d %s %p\n", __FILE__, __LINE__, __FUNCTION__, it); 
  it->base.clone = file_clone;
  it->base.next_segment = file_next_segment;
  it->base.destroy = file_destroy;
  it->base.last = file_last;
  it->base.next = file_next;
  it->base.get = file_get;

  it->plot = plot;
  g_assert (plot->template);
  it->dimensions = (context->plot_param.axes_type == AXES_3d) ? 3 :
    (plot->plot_type == PLOT_histogram) ? 1 : 2;
  it->end_of_data = false;
  it->segmented = segmented;

  it->fp = fopen (plot->filename, "r");
  if (it->fp == NULL)
    return NULL;

  it_next ( (struct sample_iterator *) it);
  
  return (struct sample_iterator *) it;
}

#else

struct my_sample_iterator
{
  struct sample_iterator base;
  const struct datum *data;
  int ndata;
  int i;
  int seg;
  const struct plot_parameters *plot;
};





static struct sample_iterator * my_create_with_segment (const struct gse_ctx *context, const struct plot_parameters *, int);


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
    it = my_create_with_segment (in_->context, in->plot, in->seg + 1);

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
it_create (const struct gse_ctx *context, const struct plot_parameters *plot, bool segmented)
{
  if (segmented)
    return my_create_with_segment (context, plot, 0);
  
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

static struct sample_iterator *
my_create_with_segment (const struct gse_ctx *context, const struct plot_parameters *plot, int segment)
{
  if (plot->nlinebreak == NULL)
    {
      if (segment > 0)
	return NULL;
      g_assert (segment == 0);
      g_assert (plot->nlinebreaks == 0);
      return it_create (context, plot, false);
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


#endif
