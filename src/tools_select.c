/*
** tools_select.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:06:31 2016 XXXXXX
** Last update Wed Jan 27 07:28:14 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			tool_ten(t_struct *my_st)
{
  if (my_st->tool == 10)
    {
      if (my_st->tmp_saved == 0)
	{
	  my_st->tmp_saved = 1;
	  save(my_st, 1, 100);
	}
      back_fill(my_st->pix, WHITE);
      my_st->mario = 0;
      bunny_sound_stop(my_st->music);
      if (loading(my_st, 0) == EXIT_ON_ERROR)
	return (EXIT_ON_ERROR);
    }
  return (GO_ON);
}

int			other_tool_selection(t_struct *my_st)
{
  if (my_st->tool == 9)
    {
      if (my_st->tmp_saved == 0)
	{
	  my_st->tmp_saved = 1;
	  save(my_st, 1, 100);
	}
      back_fill(my_st->pix, WHITE);
      saving(my_st);
      my_st->mario = 0;
      bunny_sound_stop(my_st->music);
    }
  else if (my_st->tool == 12)
    {
      reverse(my_st);
      my_st->tool = my_st->last_tool;
    }
  if (tool_ten(my_st) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  return (GO_ON);
}
