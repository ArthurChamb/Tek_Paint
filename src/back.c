/*
** back.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:43:34 2016 XXXXXX
** Last update Wed Jan 27 02:15:17 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			tmp_fill(TBX *pix, t_struct *my_st)
{
  t_color		*col;
  int			i;
  int			j;
  t_color		*pixs;

  j = -1;
  col = pix->pixels;
  pixs = (t_color *)my_st->pix->pixels;
  while (++j <= my_st->pix->clipable.clip_height)
    {
      i = -1;
      while (++i <= my_st->pix->clipable.clip_width)
	col[j * pix->clipable.clip_width + i].full
	  = pixs[j * pix->clipable.clip_width + i].full;
    }
}

void			back_fill(TBX *pix, size_t color)
{
  unsigned int		*col;
  int			i;
  int			j;

  j = -1;
  col = pix->pixels;
  while (++j <= pix->clipable.clip_height)
    {
      i = -1;
      while (++i <= pix->clipable.clip_width)
	col[j * pix->clipable.clip_width + i] = color;
    }
}
