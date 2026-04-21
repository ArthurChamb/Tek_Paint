/*
** tekline.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:43:26 2016 XXXXXX
** Last update Tue Jan 26 10:43:28 2016 XXXXXX
*/

#include <math.h>
#include "lapin.h"
#include "my_header.h"

int			pos_pixel(TBX *pix, int x, int y, t_color *color)
{
  TBP	pos[1];

  pos[0].x = x;
  pos[0].y = y;
  tekpixel(pix, pos, color);
  return (0);
}

void			down_line(TBX *img, TBP *pos, t_color *color)
{
  int			i;
  int			x;
  int			y;
  int			diff;
  int			neg_x;
  int			neg_y;

  neg_x = ((pos[1].x - pos[0].x) > 0) ? 1 : -1;
  neg_y = ((pos[1].y - pos[0].y) > 0) ? 1 : -1;
  x = pos[0].x;
  i = 1;
  y = pos[0].y;
  diff = abs(pos[1].y - pos[0].y) / 2;
  while (i <= abs(pos[1].y - pos[0].y))
    {
      y = y + neg_y;
      diff = diff + abs(pos[1].x - pos[0].x);
      if (diff >= abs(pos[1].y - pos[0].y))
	{
	  diff = diff - abs(pos[1].y - pos[0].y);
	  x = x + neg_x;
	}
      pos_pixel(img, x, y, color);
      i = i + 1;
    }
}

void			up_line(TBX *img, TBP *pos, t_color *color)
{
  int			i;
  int			x;
  int			y;
  int			diff;
  int			neg_x;
  int			neg_y;

  x = pos[0].x;
  y = pos[0].y;
  neg_x = ((pos[1].x - pos[0].x) > 0) ? 1 : -1;
  neg_y = ((pos[1].y - pos[0].y) > 0) ? 1 : -1;
  i = 1;
  diff =  abs(pos[1].x - pos[0].x) / 2;
  while (i <= abs(pos[1].x - pos[0].x))
    {
      x += neg_x;
      diff = diff + abs(pos[1].y - pos[0].y);
      if (diff >= abs(pos[1].x - pos[0].x))
	{
	  diff = diff - abs(pos[1].x - pos[0].x);
	  y = y + neg_y;
	}
      pos_pixel(img, x, y, color);
      i = i + 1;
    }
}

void		tekline(TBX *pix, TBP *pos, t_color *color)
{
  int		y_diff;
  int		x_diff;

  if (pos[1].x - pos[0].x < 0)
    x_diff = (pos[1].x - pos[0].x) * -1;
  else
    x_diff = pos[1].x - pos[0].x;
  if (pos[1].y - pos[0].y < 0)
    y_diff = (pos[1].y - pos[0].y) * -1;
  else
    y_diff = pos[1].y - pos[0].y;
  tekpixel(pix, pos, color);
  if (x_diff > y_diff)
    up_line(pix, pos, color);
  else
    down_line(pix, pos, color);
}
