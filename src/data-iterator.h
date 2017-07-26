#ifndef DATA_ITERATOR_H
#define DATA_ITERATOR_H

#include <stdbool.h>

struct sample_iterator
{
  struct sample_iterator * (*clone) (const struct sample_iterator *);
  struct sample_iterator * (*next_segment) (struct sample_iterator *);
  void (*destroy) (struct sample_iterator *);
  bool (*last) (const struct sample_iterator *);
  void (*next) (struct sample_iterator *);
  const struct datum * (*get) (const struct sample_iterator *);
};

struct datum;
struct plot_parameters;

struct sample_iterator *it_create (const struct plot_parameters *plot);
struct sample_iterator *it_create_from_data (const struct datum *data, int ndata);
struct sample_iterator *it_create_segmented (const struct plot_parameters *plot);


/* struct sample_iterator *it_clone (const struct sample_iterator *in); */
/* void it_destroy (struct sample_iterator *); */
/* bool it_last (const struct sample_iterator *it); */
/* void it_next (struct sample_iterator *it); */
/* const struct datum *it_get (const struct sample_iterator *it); */



static inline struct sample_iterator *
it_next_segment (struct sample_iterator *in)
{
  return in->next_segment (in);
}

static inline struct sample_iterator *
it_clone (const struct sample_iterator *in)
{
  return in->clone (in);
}

static inline void
it_destroy (struct sample_iterator *it)
{
  if (!it)
    return;
  it->destroy (it);
}

static inline bool
it_last (const struct sample_iterator *it)
{
  return it->last (it);
}

static inline void
it_next (struct sample_iterator *it)
{
  it->next (it);
}

static inline const struct datum *
it_get (const struct sample_iterator *it)
{
  return it->get (it);
}



#endif
