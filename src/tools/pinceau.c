/*
** pinceau.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:46:31 2016 XXXXXX
** Last update Wed Jan 27 04:04:45 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void				other_point(t_struct *my_st, int i)
{
  while (i < my_st->brush_size * 3)
    {
      my_st->line_pos[i].x = bunny_get_mouse_position()->x
	+ my_st->brush_size / 2.2 - my_st->brush_size / 4;
      my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	- my_st->brush_size * 1.5 + my_st->brush_size / 4;
      i += 2;
    }
  while (i < my_st->brush_size * 4)
    {
      my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	- my_st->brush_size * 1.5 - my_st->brush_size / 4;
      my_st->line_pos[i].y = bunny_get_mouse_position()->y
	- my_st->brush_size / 2 + my_st->brush_size / 4;
      i += 2;
    }
}

void				put_second_point_brush(t_struct *my_st)
{
  int				i;

  if (my_st->click != 0 && my_st->line_start == 2
      && (my_st->tool == 0 || my_st->tool == 13 || my_st->tool == 3))
    {
      i = 1;
      while (i < my_st->brush_size)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	    - my_st->brush_size / 4;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y
	    + my_st->brush_size / 4;
	  i += 2;
	}
      while (i < my_st->brush_size * 2)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x
	    - my_st->brush_size / 4;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	    - my_st->brush_size + my_st->brush_size / 4;
	  i += 2;
	}
      other_point(my_st, i);
    }
}

void				other_first_point(t_struct *my_st, int i)
{
  while (i < my_st->brush_size * 3)
    {
      my_st->line_pos[i].x = bunny_get_mouse_position()->x
	+ my_st->brush_size / 2.2 - my_st->brush_size / 4;
      my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	- my_st->brush_size * 1.5 + my_st->brush_size / 4;
      i += 2;
    }
  while (i < my_st->brush_size * 4)
    {
      my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	- my_st->brush_size * 1.5 - my_st->brush_size / 4;
      my_st->line_pos[i].y = bunny_get_mouse_position()->y
	- my_st->brush_size / 2 + my_st->brush_size / 4;
      i += 2;
    }
  squares(my_st);
}

void				pinceau(t_struct *my_st, int i)
{
  if (my_st->click != 0 && my_st->line_start == 1
      && (my_st->tool == 0 || my_st->tool == 13 || my_st->tool == 3))
    {
      my_st->line_start = 2;
      i = 0;
      while (i < my_st->brush_size)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	    - my_st->brush_size / 4;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y
	    + my_st->brush_size / 4;
	  i += 2;
	}
      while (i < my_st->brush_size * 2)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x
	    - my_st->brush_size / 4;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	    - my_st->brush_size + my_st->brush_size / 4;
	  i += 2;
	}
      other_first_point(my_st, i);
    }
  if (my_st->tool == 0 || my_st->tool == 13 || my_st->tool == 3)
    put_second_point_brush(my_st);
}
