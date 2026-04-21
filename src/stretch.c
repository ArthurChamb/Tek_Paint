/*
** stretch.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:43:16 2016 XXXXXX
** Last update Tue Jan 26 10:43:18 2016 XXXXXX
*/

#include "lapin.h"

void			stretch(t_bunny_pixelarray *pix,
				const t_bunny_pixelarray *ori)
{
  t_color		*pixel_array_pix;
  t_color		*pixel_array_ori;
  int			y;
  int			x;
  float			size_x;
  float			size_y;

  y = -1;
  x = -1;
  pixel_array_pix = pix->pixels;
  pixel_array_ori = ori->pixels;
  size_y = (float)(pix->clipable.clip_height) /
    (float)(ori->clipable.clip_height);
  size_x = (float)(pix->clipable.clip_width) /
    (float)(ori->clipable.clip_width);
  while (++x < (pix->clipable.clip_width))
    {
      y = -1;
      while (++y < (pix->clipable.clip_height))
	pixel_array_pix[y * pix->clipable.clip_width + x] =
	  pixel_array_ori[(int)(y / size_y) * ori->clipable.clip_width
			  + (int)(x / size_x)];
    }
}
