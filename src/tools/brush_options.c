/*
** brush_options.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:45:28 2016 XXXXXX
** Last update Wed Jan 27 08:08:55 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			brush_option(t_struct *main_struct)
{
  if (main_struct->option == 0)
    {
      main_struct->option = -1;
      if (main_struct->brush_size >= 2 && main_struct->brush_size < 20)
	main_struct->brush_size += 2;
      else if (main_struct->brush_size < 2)
	main_struct->brush_size = 2;
    }
  if (main_struct->option == 1)
    {
      main_struct->option = -1;
      if (main_struct->brush_size > 2)
	main_struct->brush_size -= 2;
      else
	main_struct->brush_size = 2;
    }
}

void			blit_options(t_struct *main_struct)
{
  int			i;

  i = -1;
  while (++i < OPTION_NB)
    bunny_blit(&main_struct->win->buffer,
	       &main_struct->options[i]->clipable,
	       &main_struct->option_pos[i]);
}
