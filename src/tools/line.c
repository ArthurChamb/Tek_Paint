/*
** line.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:46:00 2016 XXXXXX
** Last update Wed Jan 27 01:55:42 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void				put_line(t_struct *my_st, int i, int j)
{
  int				a;
  int				b;

  while (i < my_st->brush_size)
    {
      (j == 1) ? ((b = i / 2 - my_st->brush_size / 4) , (a = 0))
	: ((a = i / 2 - my_st->brush_size / 4), (b = 0));
      my_st->line_pos[i].x = bunny_get_mouse_position()->x + a;
      my_st->line_pos[i].y = bunny_get_mouse_position()->y + b;
      i += 2;
    }
}

void				draw_my_line(t_struct *my_st, int i,
					     t_color colors)
{
  int				size;

  if (my_st->line_start == 2 && my_st->click != 0)
    {
      if (my_st->tool == 4)
	size = my_st->brush_size * 8;
      else if (my_st->tool == 0 || my_st->tool == 13 || my_st->tool == 3)
	size = my_st->brush_size * 4;
      else
	size = my_st->brush_size;
      i = 0;
      while (i < size)
	{
	  if (my_st->tool == 3)
	    tekline(my_st->tmp_line_pix, &my_st->line_pos[i], &colors);
	  else
	    tekbrush(my_st->pix, &my_st->line_pos[i], &colors);
	  i += 2;
	}
    }
}

void				apply_line(t_struct *my_st)
{
  int				i;
  int				a;

  a = 0;
  if (my_st->click == 0 && my_st->line_start >= 2)
    {
      i = 0;
      while (i < my_st->brush_size * 4)
	{
	  if (my_st->tool == 3)
	    {
	      if (my_st->line_start == 3)
		tekline(my_st->pix, &my_st->line_pos[a], &my_st->color);
	      else
		tekline(my_st->pix, &my_st->line_pos[a], &my_st->color2);
	    }
	  i += 2;
	  a += 2;
	}
      my_st->line_start = 0;
    }
}

void				lines(t_struct *my_st)
{
  if (my_st->click != 0 && my_st->line_start != 0)
    {
      if (my_st->line_start == 1)
	{
	  my_st->line_start = 2;
	  if (my_st->tool == 7)
	    put_line(my_st, 0, 0);
	  else if (my_st->tool == 6)
	    put_line(my_st, 0, 1);
	}
      if (my_st->line_start == 2)
	{
	  if (my_st->tool == 7)
	    put_line(my_st, 1, 0);
	  else if (my_st->tool == 6)
	    put_line(my_st, 1, 1);
	}
    }
}

int				line(t_struct *my_st)
{
  t_color			colors;

  if (my_st->click == 1)
    (colors = my_st->color);
  else if (my_st->click == 2)
    (colors = my_st->color2);
  if (my_st->tool == 13)
    colors.full = WHITE;
  if (my_st->line_start == 0 && my_st->click != 0)
    my_st->line_start = 1;
  if (my_st->tool == 4)
    put_line_circle(my_st);
  else if (my_st->tool == 0 || my_st->tool == 13 || my_st->tool == 3)
    pinceau(my_st, 0);
  lines(my_st);
  if (my_st->line_start != 0)
    {
      if (my_st->tool == 3)
	tmp_fill(my_st->tmp_line_pix, my_st);
      draw_my_line(my_st, -1, colors);
    }
  apply_line(my_st);
  return (0);
}
