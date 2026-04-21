/*
** alpha.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:42:03 2016 XXXXXX
** Last update Tue Jan 26 10:42:04 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			change_pixel(t_color *pix_array,
				     unsigned int color,
				     int position)
{
  unsigned int		alpha_color;
  t_color		colors;

  colors.full = color;
  alpha_color = pix_array[position].argb[3];
  pix_array[position].argb[0] = ((pix_array[position].argb[0]
				  * (255 - alpha_color)) + colors.argb[0]
				 * alpha_color) / 255;
  pix_array[position].argb[1] = ((pix_array[position].argb[1]
				  * (255 - alpha_color)) + colors.argb[1]
				 * alpha_color) / 255;
  pix_array[position].argb[2] = ((pix_array[position].argb[2]
				  * (255 - alpha_color)) + colors.argb[2]
				 * alpha_color) / 255;
  pix_array[position].argb[3] = 255;
}

void			init_alpha(t_struct *my_st, unsigned int alpha_color)
{
  TBP			pos;
  t_color		*pix;
  int			width;

  pix = my_st->tmp_line_pix->pixels;
  width = my_st->tmp_line_pix->clipable.clip_width;
  pos.x = -1;
  while (++pos.x < width)
    {
      pos.y = -1;
      while (++pos.y < my_st->tmp_line_pix->clipable.clip_height)
	{
	  if (pix[pos.y * width + pos.x].full >= alpha_color - 0x00BBBBBB && pix
	      [pos.y * width + pos.x].full <= alpha_color + 0x00BBBBBB)
	    pix[pos.y * width + pos.x].argb[3] = 255;
	  else
	    pix[pos.y * width + pos.x].argb[3] = 0;
	}
    }
}

void			set_alpha(t_struct *my_st)
{
  TBP			pos;
  TBP			pos2;
  t_color		*pix;
  int			width;

  pix = my_st->tmp_line_pix->pixels;
  width = my_st->tmp_line_pix->clipable.clip_width;
  pos.x = -1;
  while (++pos.x < width)
    {
      pos.y = -1;
      pos2.x = my_st->pos.x + pos.x;
      while (++pos.y < my_st->tmp_line_pix->clipable.clip_height)
	{
	  pos2.y = my_st->pos.y + pos.y;
	  if (pix[pos.y * width + pos.x].argb[3] == 255)
	    change_pixel(pix, tekgetpixel(my_st->pix, &pos2),
			 pos.y * width + pos.x);
	}
    }
}

void			set_player_alpha(t_struct *my_st)
{
  int			i;
  TBP			pos;
  TBP			pos2;
  t_color		*pix;
  int			width;

  i = -1;
  while (++i < ALL_IMG)
    {
      pix = my_st->player->player_img[i]->pixels;
      width = my_st->player->player_img[i]->clipable.clip_width;
      pos.x = - 1;
      while (++pos.x < width)
	{
	  pos.y = - 1;
	  pos2.x = my_st->player->pos.x + pos.x;
	  while (++pos.y < my_st->player->player_img[i]->clipable.clip_height)
	    {
	      pos2.y = my_st->player->pos.y + pos.y;
	      if (pix[pos.y * width + pos.x].argb[3] == 255)
		change_pixel(pix, tekgetpixel(my_st->pix, &pos2),
			     pos.y * width + pos.x);
	    }
	}
    }
}

void			init_player_alpha(t_player *my_player)
{
  int			i;
  TBP			pos;
  t_color		*pix;
  int			width;
  unsigned int		alpha_color;

  i = -1;
  while (++i < ALL_IMG)
    {
      pix = my_player->player_img[i]->pixels;
      width = my_player->player_img[i]->clipable.clip_width;
      pos.x = - 1;
      alpha_color = pix[1].full;
      while (++pos.x < width)
	{
	  pos.y = - 1;
	  while (++pos.y < my_player->player_img[i]->clipable.clip_height)
	    {
	      if (pix[pos.y * width + pos.x].full ==  alpha_color)
		pix[pos.y * width + pos.x].argb[3] = 255;
	      else
		pix[pos.y * width + pos.x].argb[3] = 0;
	    }
	}
    }
}
