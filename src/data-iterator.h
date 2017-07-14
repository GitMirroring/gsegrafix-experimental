#ifndef DATA_ITERATOR_H
#define DATA_ITERATOR_H

#include <stdbool.h>

struct sample_iterator
{
  const struct datum *data;
  int ndata;
  int i;
};

struct datum;
struct plot_parameters;

struct sample_iterator *it_create (const struct plot_parameters *plot);


void it_destroy (struct sample_iterator *);

void it_advance_to (struct sample_iterator *it, int i);

void it_begin (struct sample_iterator *it);

bool it_last (const struct sample_iterator *it);

void it_next (struct sample_iterator *it);

const struct datum *it_get (const struct sample_iterator *it);

#endif
