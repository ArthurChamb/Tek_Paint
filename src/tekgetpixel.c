/*
** tekgetpixel.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:44:25 2016 XXXXXX
** Last update Tue Jan 26 10:44:27 2016 XXXXXX
*/

#include "lapin.h"

unsigned int			tekgetpixel(t_bunny_pixelarray *pix,
					    t_bunny_position *pos)
{
  unsigned int			*pix_arrays;

  pix_arrays = pix->pixels;
  if (!((pos->x < 0) || pos->y < 0 || pos->x > pix->clipable.clip_width
	|| pos->y > pix->clipable.clip_height))
    return (pix_arrays[pix->clipable.clip_width * pos->y + pos->x]);
  return (0);
}
