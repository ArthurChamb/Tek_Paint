/*
** save.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:07:58 2016 XXXXXX
** Last update Wed Jan 27 08:16:54 2016 XXXXXX
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "lapin.h"
#include "my_header.h"

void			saving(t_struct *my_st)
{
  my_st->nb_letter = 20;
  my_st->letter.p_pos.y = 350;
  print_lapin(my_st, "name");
  my_st->nb_letter += 1;
  print_lapin(my_st, "your");
  my_st->nb_letter += 1;
  print_lapin(my_st, "project");
  my_st->nb_letter = 30;
  my_st->letter.p_pos.y = 400;
  print_lapin(my_st, my_st->file);
}

int			get_key(t_struct *my_st, char key)
{
  int			i;

  i = 0;
  while (my_st->file[i])
    i++;
  if ((my_st->file = str_realloc(my_st->file, i + 2)) == NULL)
    return (EXIT_ON_ERROR);
  my_st->file[i] = key;
  my_st->file[i + 1] = '\0';
  return (GO_ON);
}

int			save(t_struct *my_st, int tmp, int j)
{
  int			i;
  int			fd;
  unsigned int		*pixarray;

  pixarray = my_st->pix->pixels;
  if (tmp == 0)
    {
      good_save(my_st);
      if ((fd = open(my_st->file, O_RDWR | O_CREAT, 00644)) == 1)
	return (1);
    }
  else if ((fd = open(".tmp", O_RDWR | O_CREAT, 00644)) == 1)
    return (1);
  while (j++ < my_st->pix->clipable.clip_height)
    {
      i = 160;
      while (i++ < my_st->pix->clipable.clip_width)
	write(fd, &pixarray[i + j * my_st->pix->clipable.clip_width], 4);
    }
  close(fd);
  bunny_free(my_st->file);
  if ((my_st->file = bunny_malloc(sizeof(char) * 1)) == NULL)
    return (EXIT_ON_ERROR);
  my_st->file[0] = '\0';
  return (0);
}
