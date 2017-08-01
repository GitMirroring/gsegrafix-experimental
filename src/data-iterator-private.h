struct sample_iterator
{
  const struct gse_ctx *context;
  struct sample_iterator * (*clone) (const struct sample_iterator *);
  struct sample_iterator * (*next_segment) (struct sample_iterator *);
  void (*destroy) (struct sample_iterator *);
  bool (*last) (const struct sample_iterator *);
  void (*next) (struct sample_iterator *);
  const struct gse_datum * (*get) (const struct sample_iterator *);
};
