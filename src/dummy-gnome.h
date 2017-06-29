#ifndef DUMMY_GNOME_H
#define DUMMY_GNOME_H

typedef gpointer GnomeCanvasItem ;
typedef struct
{
  int num_points;
  double *coords;
} GnomeCanvasPoints;
GnomeCanvasItem* gnome_canvas_item_new(GnomeCanvasItem *x,...);
void *gnome_canvas_points_new (int);
void gnome_canvas_points_unref (void*);
void gnome_canvas_item_set (GnomeCanvasItem*,...);
void gnome_canvas_item_raise_to_top (GnomeCanvasItem*);
void* gnome_canvas_item_get_bounds();
void *art_affine_rotate (double *, int);
void *art_affine_translate (double *, int, int);
void *gnome_canvas_item_affine_absolute (void *, double*);
void *gnome_canvas_item_affine_relative (void*, double*);
typedef gpointer GnomeCanvasGroup;
enum
  {GNOME_TYPE_CANVAS_PIXBUF ,
   GNOME_TYPE_CANVAS_LINE ,
   GNOME_TYPE_CANVAS_TEXT ,
   GNOME_TYPE_CANVAS_RECT,
   GNOME_TYPE_CANVAS_POLYGON,
   GNOME_TYPE_CANVAS_ELLIPSE,
   GTK_ANCHOR_SOUTH_WEST ,
   GTK_ANCHOR_SOUTH_EAST ,
   GTK_ANCHOR_NORTH_EAST,
   GTK_ANCHOR_NORTH_WEST,
   GTK_ANCHOR_WEST ,
   GTK_ANCHOR_EAST ,
   GTK_ANCHOR_NORTH ,
   GTK_ANCHOR_SOUTH ,
   GTK_ANCHOR_CENTER
  };

#endif
