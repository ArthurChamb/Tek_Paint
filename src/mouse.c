/*
** mouse.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:44:02 2016 XXXXXX
** Last update Wed Jan 27 07:28:08 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			option_click(t_struct *my_st)
{
  int			i;

  i = -1;
  while (++i < OPTION_NB)
    if (my_st->mouse_pos->x >= my_st->option_pos[i].x
	&& my_st->mouse_pos->y >= my_st->option_pos[i].y
	&& my_st->mouse_pos->x <= my_st->options[i]->clipable.clip_width
	+ my_st->option_pos[i].x
	&& my_st->mouse_pos->y <= my_st->options[i]->clipable.clip_height
	+ my_st->option_pos[i].y)
      return (i);
  return (-1);
}

int			tool_click(t_struct *my_st)
{
  int			i;

  i = -1;
  while (++i < TOOL_NB)
    if (my_st->mouse_pos->x >= my_st->tool_pos[i].x
	&& my_st->mouse_pos->y >= my_st->tool_pos[i].y
	&& my_st->mouse_pos->x <= my_st->tools[i]->clipable.clip_width
	+ my_st->tool_pos[i].x
	&& my_st->mouse_pos->y <= my_st->tools[i]->clipable.clip_height
	+ my_st->tool_pos[i].y)
      return (i);
  return (-1);
}

void			tool_box_selection(t_struct *my_st)
{
  int			tool;
  int			option;

  if ((tool = tool_click(my_st)) != -1)
    {
      if (tool == 2)
	{
	  tool = -1;
	  my_st->show_color = ((my_st->show_color == 0) ? 1 : 0);
	}
      else
	{
	  if (my_st->tool != 5 && my_st->tool != 9 && my_st->tool != 10)
	    my_st->last_tool = my_st->tool;
	  else
	    my_st->last_tool = my_st->last_tool;
	  my_st->tool = tool;
	}
    }
  else if ((option = option_click(my_st)) != -1)
    my_st->option = option;
}

t_bunny_response	my_mouse(t_bunny_event_state state,
				 t_bunny_mousebutton key, void *data)
{
  t_struct		*my_st;

  my_st = data;
  if (my_st->line_start >= 3)
    my_st->line_start = 0;
  if (state == GO_DOWN)
    {
      if (key == BMB_LEFT)
	{
	  tool_box_selection(my_st);
	  my_st->click = 1;
	}
      else if (key == BMB_RIGHT)
	my_st->click = 2;
    }
  else if (state == GO_UP && (key == BMB_LEFT || key == BMB_RIGHT))
    {
      if (my_st->click == 1)
	my_st->line_start = 3;
      else if (my_st->click == 2)
	my_st->line_start = 4;
      my_st->click = 0;
    }
  return (GO_ON);
}
