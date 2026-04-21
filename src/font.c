/*
** font.c for  in /home/XXXXXX/rendu/Infographie/gfx_tekpaint
**
** Made by XXXXXX Arthur
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 21:45:56 2016 XXXXXX
** Last update Wed Jan 27 08:17:28 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			print_lapin(t_struct *my_st, char *str)
{
  int			i;

  i = 0;
  while (str[i] != '\0')
    {
      if ((str[i] < 97 && str[i] != '\0') || (str[i] > 122 && str[i] != '\0'))
	i = i + 1;
      make_let_struct(my_st, str[i]);
      if (str[i] != '\0')
	i = i + 1;
    }
}

int			str_all(char *dest, char *src, int mode, int size)
{
  int			i;
  int			j;

  i = 0;
  j = size;
  if (mode == 0)
    {
      i = -1;
      while (++i != size)
	dest[i] = '\0';
    }
  else if (mode == 1)
    {
      while (dest[i] != '\0')
	i = i + 1;
      while (src[j] != '\0')
	{
	  dest[i++] = src[j];
	  j = j + 1;
	}
      dest[i] = '\0';
    }
  return (0);
}

char			*str_realloc(char *str, int size)
{
  char			*tmp;

  if ((tmp = bunny_malloc(sizeof(char) * size)) == NULL)
    return (NULL);
  str_all(tmp, NULL, 0, size);
  str_all(tmp, str, 1, 0);
  bunny_free(str);
  return (tmp);
}

int			make_let_struct(t_struct *my_st, int key)
{
  int			i;

  i = 0;
  while (my_st->alph[i] != key && (my_st->alph[i]))
    i = i + 1;
  my_st->letter.width = 11;
  my_st->letter.height = 14;
  my_st->letter.p_pos.x = (my_st->nb_letter * 11 + 2);
  my_st->letter.l_pos.x = ((i * 11) + (i * 2));
  if (my_st->letter.p_pos.x >= 940)
    {
      my_st->nb_letter = 30;
      my_st->letter.p_pos.x = (my_st->nb_letter * 11 + 2);
      my_st->letter.p_pos.y = my_st->letter.p_pos.y + 18;
    }
  my_st->nb_letter = my_st->nb_letter + 1;
  font(my_st, &my_st->letter, my_st->letter.p_pos.x, my_st->letter.p_pos.y);
  return (0);
}

int			font(t_struct *my_st, t_letter *letter, int x_p,
			     int y_p)
{
  int			*pix;
  int			*fp;
  int			x_l;
  int			y_l;

  x_l = letter->l_pos.x;
  y_l = letter->l_pos.y - 1;
  pix = my_st->pix->pixels;
  fp = my_st->font_pix->pixels;
  while (++y_l != (letter->l_pos.y + letter->height))
    {
      x_l = letter->l_pos.x - 1;
      x_p = letter->p_pos.x - 1;
      while (++x_l != (letter->l_pos.x + letter->width))
	{
	  pix[my_st->pix->clipable.clip_width * y_p + ++x_p] =
	    fp[my_st->font_pix->clipable.clip_width * y_l + x_l];
	}
      y_p = y_p + 1;
    }
  return (0);
}
