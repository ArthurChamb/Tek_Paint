/*
** pinceau_full.c for  in /home/XXXXXX/rendu/Paint/gfx_tekpaint/src/tools
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Wed Jan 27 04:03:06 2016 XXXXXX
** Last update Wed Jan 27 04:04:05 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int				condition(t_struct *my_st, int x, int y)
{
  if (!((my_st->mouse_pos->x + my_st->brush_size / 4 - x < 0)
	|| my_st->mouse_pos->y - y + my_st->brush_size / 4 < 0
	|| my_st->mouse_pos->x + 1 - x + my_st->brush_size / 4
	> my_st->pix->clipable.clip_width
	|| my_st->mouse_pos->y - y + my_st->brush_size / 4
	> my_st->pix->clipable.clip_height))
    return (0);
  return (1);
}

void				squares(t_struct *my_st)
{
  int				*pixarray;
  t_color			colors;
  int				x;
  int				y;

  (my_st->click == 1) ? (colors = my_st->color) : (colors = my_st->color2);
  pixarray = my_st->pix->pixels;
  y = my_st->brush_size / 2 + 1;
  if (my_st->mouse_pos->x == 0)
    return ;
  while (--y > 0)
    {
      x = (my_st->brush_size / 2) + 1;
      while (--x > 0)
	{
	  if (condition(my_st, x, y) == 0)
	    pixarray[(my_st->mouse_pos->y + my_st->brush_size / 4 - y)
		     * my_st->pix->clipable.clip_width
		     + my_st->mouse_pos->x + my_st->brush_size / 4 - x]
	      = colors.full;
	}
    }
}
