/*
** line_circle.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 01:00:28 2016 XXXXXX
** Last update Tue Jan 26 01:21:36 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void				put_second_point_circle(t_struct *my_st)
{
  int				i;

  if (my_st->click != 0 && my_st->line_start == 2)
    {
      i = 1;
      while (my_st->tool == 4 && i < my_st->brush_size * 4)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	    - my_st->brush_size / 1.1;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y;
	  i += 2;
	}
      while (my_st->tool == 4 && i < my_st->brush_size * 8)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	    - (my_st->brush_size / 0.34);
	  i += 2;
	}
    }
}

void				put_line_circle(t_struct *my_st)
{
  int				i;

  if (my_st->click != 0 && my_st->line_start == 1)
    {
      my_st->line_start = 2;
      i = 0;
      while (my_st->tool == 4 && i < my_st->brush_size * 4)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x + i / 2
	    - my_st->brush_size / 1.1;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y;
	  i += 2;
	}
      while (my_st->tool == 4 && i < my_st->brush_size * 8)
	{
	  my_st->line_pos[i].x = bunny_get_mouse_position()->x;
	  my_st->line_pos[i].y = bunny_get_mouse_position()->y + i / 2
	    - (my_st->brush_size / 0.34);
	  i += 2;
	}
    }
  put_second_point_circle(my_st);
}
