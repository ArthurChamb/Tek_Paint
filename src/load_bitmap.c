/*
** load_bitmap.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:43:56 2016 XXXXXX
** Last update Wed Jan 27 03:50:57 2016 XXXXXX
*/

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "lapin.h"
#include "my_header.h"

unsigned int				get_elem(char *buf, int index)
{
  t_color				colors;
  int					i;

  i = -1;
  while (++i <= 4)
    colors.argb[i] = buf[index + i];
  return (colors.full);
}

unsigned int				get_colors(char *buf, int index)
{
  t_color				colors;

  colors.argb[3] = buf[index + 0];
  colors.argb[2] = buf[index + 1];
  colors.argb[1] = buf[index + 2];
  colors.argb[0] = buf[index + 3];
  return (colors.full);
}

TBX					*get_image(t_loadbmp *elems, TBX *pix)
{
  unsigned int				x;
  int					y;
  char					*buffer;

  y = elems->height;
  if ((buffer = bunny_malloc(sizeof(char)
			     * elems->width * elems->height * 4)) == NULL)
    return (NULL);
  if (read(elems->fd, buffer, elems->width * elems->height * 4) == -1)
    return (NULL);
  elems->j = 0;
  while (--y >= 0)
    {
      x = -1;
      while (++x < elems->width)
	{
	  elems->pix_array[y * elems->width + x] = get_colors(buffer, elems->j);
	  elems->j += 4;
	}
    }
  return (pix);
}

TBX					*load_bitmap(const char *file)
{
  TBX					*pix;
  t_loadbmp				elems;
  char					trash[50];

  if ((elems.fd = open(file, O_RDONLY)) == -1
      || read(elems.fd, elems.size_data, 54) == -1)
    return (NULL);
  elems.size = get_elem(elems.size_data, 10);
  elems.width = get_elem(elems.size_data, 18);
  elems.height = get_elem(elems.size_data, 22);
  if ((read(elems.fd, trash, elems.size - 54) == -1)
      || (pix = bunny_new_pixelarray(elems.width, elems.height)) == NULL)
    return (NULL);
  elems.pix_array = pix->pixels;
  if ((pix = get_image(&elems, pix)) == NULL)
    return (NULL);
  close (elems.fd);
  return (pix);
}
