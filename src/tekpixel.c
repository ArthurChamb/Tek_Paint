/*
** tekpixel.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:44:35 2016 XXXXXX
** Last update Wed Jan 27 02:28:53 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			tekpixel(TBX *pix, TBP *pos, t_color *color)
{
  int			*pix_arrays;

  pix_arrays = pix->pixels;
  if (!((pos->x < 0) || pos->y < 0 || pos->x > pix->clipable.clip_width
	|| pos->y > pix->clipable.clip_height))
    pix_arrays[pix->clipable.clip_width * pos->y + pos->x] = color->full;
}
