/*
** circle_brush.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:45:37 2016 XXXXXX
** Last update Tue Jan 26 10:45:39 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			pos_pix(TBX *pix, int x, int y, int color)
{
  TBP			pos;
  t_color		col[1];

  pos.x = x;
  pos.y = y;
  col[0].full = color;
  tekpixel(pix, &pos, col);
  return (0);
}

void			tekcircle(TBX *pix, TBP *pos, double radius,
				  unsigned int color)
{
  int			x;
  int			y;
  int			m;

  x = 0;
  y = radius;
  m = 5 - (4 * radius);
  while (x <= y)
    {
      pos_pix(pix, (x + pos[0].x), (y + pos[0].y), color);
      pos_pix(pix, (y + pos[0].x), (x + pos[0].y), color);
      pos_pix(pix, (-x + pos[0].x), (y + pos[0].y), color);
      pos_pix(pix, (-y + pos[0].x), (x + pos[0].y), color);
      pos_pix(pix, (x + pos[0].x), (-y + pos[0].y), color);
      pos_pix(pix, (y + pos[0].x), (-x + pos[0].y), color);
      pos_pix(pix, (-x + pos[0].x), (-y + pos[0].y), color);
      pos_pix(pix, (-y + pos[0].x), (-x + pos[0].y), color);
      if (m > 0)
	{
	  y = y - 1;
	  m = m - (8 * y);
	}
      x = x + 1;
      m = m + (8 * x) + 4;
    }
}

void				circle_brush(t_struct *my_st)
{
  t_color			colors;
  TBP				pos[1];
  int				i;

  i = 1;
  (my_st->click == 1) ? (colors = my_st->color) : (colors = my_st->color2);
  pos[0].x = my_st->mouse_pos->x;
  pos[0].y = my_st->mouse_pos->y;
  while (i != my_st->brush_size)
    {
      tekcircle(my_st->pix, pos, i, colors.full);
      i = i + 1;
    }
  i = 1;
  pos[0].x = pos[0].x + 1;
  while (i != my_st->brush_size)
    {
      tekcircle(my_st->pix, pos, i, colors.full);
      i = i + 1;
    }
}
