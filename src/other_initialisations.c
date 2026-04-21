/*
** other_initialisations.c for  in /home/XXXXXX/rendu/Paint/gfx_tekpaint/src
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:02:30 2016 XXXXXX
** Last update Wed Jan 27 05:39:45 2016 XXXXXX
*/

#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include "lapin.h"
#include "my_header.h"

void			init_other_pos(t_struct *my_st)
{
  my_st->tool_pos[4].y = 20;
  my_st->tool_pos[5].x = 410;
  my_st->tool_pos[5].y = 20;
  my_st->tool_pos[6].x = 480;
  my_st->tool_pos[6].y = 20;
  my_st->tool_pos[7].x = 550;
  my_st->tool_pos[7].y = 20;
}

void			init_letters(t_struct *my_st)
{
  int			i;

  i = -1;
  while (++i != 26)
    my_st->alph[i] = 'a' + i;
  my_st->alph[26] = '\0';
}

int			read_all(t_struct *my_st, int i, struct dirent *file,
				 DIR *dir)
{
  int			j;

  j = 0;
  while ((file = readdir(dir)) != NULL)
    {
      i = 0;
      if (file->d_name[0] != '.')
	{
	  my_st->nb_save = my_st->nb_save + 1;
	  while (file->d_name[i])
	    i = i + 1;
	  if ((my_st->save[j] = bunny_malloc(sizeof(char) * (i + 1))) == NULL)
	    return (EXIT_ON_ERROR);
	  str_all(my_st->save[j], NULL, 0, i + 1);
	  str_all(my_st->save[j], file->d_name, 1, 0);
	  j = j + 1;
	}
    }
  my_st->save[j] = NULL;
  return (GO_ON);
}

int			init_save(t_struct *my_st)
{
  DIR			*dir;
  struct dirent		*file;
  int			i;

  i = 0;
  my_st->nb_save = 0;
  if ((dir = opendir("save")) == NULL)
    return (EXIT_ON_ERROR);
  while ((file = readdir(dir)) != NULL)
    {
      if (file->d_name[0] != '.')
	i = i + 1;
    }
  closedir(dir);
  if ((my_st->save = bunny_malloc(sizeof(char *) * (i + 1))) == NULL
      || (dir = opendir("save")) == NULL
      || read_all(my_st, i, file, dir) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  closedir(dir);
  return (GO_ON);
}
