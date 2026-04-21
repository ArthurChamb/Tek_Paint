/*
** reverse.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 21:44:27 2016 XXXXXX
** Last update Tue Jan 26 21:44:29 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			reverse(t_struct *main_struct)
{
  t_color		tmp;
  t_color		*tab;
  int			i;

  tab = main_struct->pix->pixels;
  i = main_struct->pix->clipable.clip_width *
    main_struct->pix->clipable.clip_height;
  while (i >= 0)
    {
      tmp = tab[i];
      tmp.argb[0] = 255 - tab[i].argb[0];
      tmp.argb[1] = 255 - tab[i].argb[1];
      tmp.argb[2] = 255 - tab[i].argb[2];
      tab[i] = tmp;
      i--;
    }
}
