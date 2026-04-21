/*
** saves_end.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint/src
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Wed Jan 27 05:54:49 2016 XXXXXX
** Last update Wed Jan 27 07:19:03 2016 XXXXXX
*/

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "lapin.h"
#include "my_header.h"

char			*erase_ext(char *str)
{
  int			i;
  int			j;
  char			*tmp;

  i = 0;
  j = 0;
  while (str[i] != '.' && str[i])
    i++;
  if ((tmp = bunny_malloc(sizeof(char) * (i + 1))) == NULL)
    return (NULL);
  while (j != i)
    {
      tmp[j] = str[j];
      j++;
    }
  tmp[j] = 0;
  return (tmp);
}

int			loading(t_struct *my_st, int i)
{
  int			j;
  char			*name;

  init_loading(my_st, &i, &j);
  while (my_st->save[i] != NULL)
    {
      my_st->nb_letter = 30 + j;
      if (i == my_st->select_nbr)
	{
	  my_st->nb_letter -= 1;
	  print_lapin(my_st, "x");
	  my_st->nb_letter += 1;
	}
      if ((name = erase_ext(my_st->save[i])) == NULL)
	return (EXIT_ON_ERROR);
      print_lapin(my_st, name);
      if (my_st->letter.p_pos.y > 700)
	{
	  my_st->letter.p_pos.y = 200;
	  j = j + 20;
	}
      my_st->letter.p_pos.y += 30;
      i = i + 1;
    }
  return (GO_ON);
}

int			modes(t_struct *my_st, int mode, int *fd)
{
  char			*path;

  if (mode == 0)
    {
      if (my_st->save[my_st->select_nbr] == NULL)
	return (0);
      if ((path = save_path(my_st)) == NULL)
	return (EXIT_ON_ERROR);
      if ((*fd = open(path, O_RDONLY)) == 1)
	return (1);
    }
  else
    {
      if ((*fd = open(".tmp", O_RDONLY)) == 1)
	return (1);
    }
  return (0);
}

int			load(t_struct *my_st, int mode)
{
  int			fd;
  unsigned int		*pixarray;
  unsigned int		value;
  int			i;
  int			j;

  pixarray = my_st->pix->pixels;
  my_st->tool = my_st->last_tool;
  if (modes(my_st, mode, &fd) == 1)
    return (1);
  j = 100;
  while (j++ < my_st->pix->clipable.clip_height)
    {
      i = 160;
      while (i++ < my_st->pix->clipable.clip_width)
	{
	  if (read(fd, &value, 4) < 0)
	    return (1);
	  pixarray[i + j * my_st->pix->clipable.clip_width] = value;
	}
    }
  return (0);
}
