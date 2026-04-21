/*
** paintbucket.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Mon Jan 25 20:58:26 2016 XXXXXX
** Last update Mon Jan 25 20:58:30 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			search(int a, int b, t_struct *my_st,
			       t_struct my_struct, int i)
{
  int			width;
  TBP			pos;
  unsigned int		*col;

  col = my_st->pix->pixels;
  width = my_st->pix->clipable.clip_width;
  if (my_struct.y < my_st->pix->clipable.clip_height - 1
      && my_struct.x < my_st->pix->clipable.clip_width - 1 && my_struct.x > 1
      && my_struct.y > 1 && col[width * (my_struct.y + a) + (my_struct.x + b)]
      == my_st->to_replac.full && my_st->to_replac.full != my_st->color.full
      )
    {
      my_st->i++;
      my_struct.y += a;
      my_struct.x += b;
      pos.x = my_struct.x;
      pos.y = my_struct.y;
      tekpixel(my_st->pix, &pos, &my_st->color);
      fill(my_st, my_struct, i);
    }
}

int			fill(t_struct *my_st, t_struct my_struct, int i)
{
  if (i == 0)
    search(1, 0, my_st, my_struct, i);
  if (i == 1)
    search(-1, 0, my_st, my_struct, i);
  search(0, 1, my_st, my_struct, i);
  search(0, -1, my_st, my_struct, i);
  return (0);
}

void			paint_bucket(t_struct *my_st)
{
  unsigned int		*col;
  int			width;
  t_struct		my_struct;

  width = my_st->pix->clipable.clip_width;
  my_st->i = 0;
  col = my_st->pix->pixels;
  my_struct.x = my_st->mouse_pos->x;
  my_struct.y = my_st->mouse_pos->y;
  my_st->to_replac.full = col[width * my_struct.y + my_struct.x];
  col[width * my_struct.y + my_struct.x] = my_st->color.full;
  fill(my_st, my_struct, 0);
  fill(my_st, my_struct, 1);
}
