/*
** saves.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint/src
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Wed Jan 27 05:49:38 2016 XXXXXX
** Last update Wed Jan 27 06:23:15 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			good_save(t_struct *my_st)
{
  char			*tmp;

  if ((tmp = bunny_malloc(sizeof(char)
			  * (my_strlen(my_st->file) + 10))) == NULL)
    return (EXIT_ON_ERROR);
  str_all(tmp, NULL, 0, my_strlen(my_st->file) + 10);
  str_all(tmp, "save/", 1, 0);
  str_all(tmp, my_st->file, 1, 0);
  str_all(tmp, ".ytpa", 1, 0);
  bunny_free(my_st->file);
  my_st->file = tmp;
  return (GO_ON);
}

void			my_set_color_full(t_bunny_pixelarray *pix,
					  unsigned int color)
{
  int			i;
  int			*col;

  col = pix->pixels;
  i = 0;
  while (i != pix->clipable.buffer.width * pix->clipable.buffer.height)
    {
      col[i] = color;
      i = i + 1;
    }
}

void			init_loading(t_struct *my_st, int *i, int *j)
{
  *i = 0;
  my_st->nb_letter = 20;
  my_st->letter.p_pos.y = 150;
  print_lapin(my_st, "load");
  my_st->nb_letter += 1;
  print_lapin(my_st, "your");
  my_st->nb_letter += 1;
  print_lapin(my_st, "project");
  my_st->nb_letter = 30;
  *j = 1;
  my_st->letter.p_pos.y = 200;
  cancel_load(my_st);
}

void			cancel_load(t_struct *my_st)
{
  if (my_st->select_nbr == -1)
    {
      my_st->nb_letter -= 1;
      print_lapin(my_st, "x");
      my_st->nb_letter += 1;
    }
  print_lapin(my_st, "cancel");
  my_st->letter.p_pos.y += 30;
}

char			*save_path(t_struct *my_st)
{
  char			*str;

  if ((str = bunny_malloc(sizeof(char)
			  * (my_strlen(my_st->save[my_st->select_nbr]) + 5)))
      == NULL)
    return (NULL);
  str_all(str, NULL, 0, my_strlen(my_st->save[my_st->select_nbr]) + 5);
  str_all(str, "save", 1, 0);
  str_all(str, "/", 1, 0);
  str_all(str, my_st->save[my_st->select_nbr], 1, 0);
  return (str);
}
