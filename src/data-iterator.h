#ifndef DATA_ITERATOR_H
#define DATA_ITERATOR_H

#include <stdbool.h>

struct sample_iterator;

struct datum;
struct plot_parameters;

struct sample_iterator *it_create (const struct plot_parameters *plot);
struct sample_iterator *it_clone (const struct sample_iterator *in);
void it_destroy (struct sample_iterator *);

void it_advance_to (struct sample_iterator *it, int i);

bool it_last (const struct sample_iterator *it);

void it_next (struct sample_iterator *it);

const struct datum *it_get (const struct sample_iterator *it);

bool it_leads (const struct sample_iterator *i1, const struct sample_iterator *i2);

struct sample_iterator *it_create_from_data (const struct datum *data, int ndata);
struct sample_iterator *it_create_with_segment (const struct plot_parameters *plot, int segment);
struct sample_iterator *it_create_subiterator (const struct sample_iterator *ifrom,
					       const struct sample_iterator *ito) ;


#endif
