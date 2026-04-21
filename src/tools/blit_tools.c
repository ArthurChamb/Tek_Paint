/*
** blit_tools.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:45:19 2016 XXXXXX
** Last update Tue Jan 26 10:45:20 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			blit_tools(t_struct *my_st)
{
  int			i;

  i = -1;
  while (++i < TOOL_NB)
    bunny_blit(&my_st->win->buffer,
	       &my_st->tools[i]->clipable,
	       &my_st->tool_pos[i]);
}
