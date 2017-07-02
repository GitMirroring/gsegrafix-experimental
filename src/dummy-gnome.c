#include "dummy-gnome.h"
#include <stdlib.h>

GnomeCanvasPoints *
gnome_canvas_points_new (int n)
{
  GnomeCanvasPoints *ptr = malloc (sizeof *ptr);

  ptr->num_points = n;
  ptr->coords = calloc (sizeof (double), n * 2);

  return ptr;
}

void
gnome_canvas_points_unref (GnomeCanvasPoints *pts)
{
  free (pts->coords);
  free (pts);
}


GnomeCanvasItem*
gnome_canvas_item_new(GnomeCanvasItem *x,...)
{
  g_critical ("Unreplaced %s\n", __FUNCTION__);
  return NULL;
}



void* gnome_canvas_item_get_bounds()
{
  return NULL;
}


void
gnome_canvas_item_set (GnomeCanvasItem*x ,...)
{
}

void
gnome_canvas_item_raise_to_top (GnomeCanvasItem*x)
{
}

