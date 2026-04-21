/*
** tools_usage.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Mon Jan 25 22:28:11 2016 XXXXXX
** Last update Wed Jan 27 00:43:56 2016 XXXXXX
*/

#include <math.h>
#include "lapin.h"
#include "my_header.h"

void			tools_usage(t_struct *my_st)
{
  if (my_st->mouse_pos->y > 100 && my_st->mouse_pos->x > 160
      && my_st->click != 0)
    {
      if (my_st->tool == 0)
	line(my_st);
      else if (my_st->tool == 1)
	paint_bucket(my_st);
      else if (my_st->tool == 4)
	circle_brush(my_st);
      else if (my_st->tool == 8)
	{
	  if (my_st->click == 1)
	    my_st->color.full = tekgetpixel(my_st->pix, my_st->mouse_pos);
	  else if (my_st->click == 2)
	    my_st->color2.full = tekgetpixel(my_st->pix, my_st->mouse_pos);
	}
    }
}
