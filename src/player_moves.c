/*
** player_moves.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Mon Jan 25 13:59:23 2016 XXXXXX
** Last update Wed Jan 27 03:40:12 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

unsigned int		color_tests(unsigned int *color2, unsigned int *color3,
				    t_player *my_player, t_struct *my_st)
{
  TBP			pos;
  unsigned int		color;

  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height / 2;
  pos.x = my_player->pos.x
    + my_player->player_img[0]->clipable.clip_width + my_player->my_idx++;
  color = tekgetpixel(my_st->pix, &pos);
  pos.x = my_player->pos.x + my_player->player_img[0]->clipable.clip_width + 1;
  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height - 1;
  *color2 = tekgetpixel(my_st->pix, &pos);
  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height - 2;
  pos.x = my_player->pos.x + my_player->player_img[0]->clipable.clip_width + 2;
  *color3 = tekgetpixel(my_st->pix, &pos);
  return (color);
}

unsigned int		color_tests_left(unsigned int *color2,
					 unsigned int *color3,
					 t_player *my_player, t_struct *my_st)
{
  TBP			pos;
  unsigned int		color;

  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height / 2;
  pos.x = my_player->pos.x - my_player->my_idx++;
  color = tekgetpixel(my_st->pix, &pos);
  pos.x = my_player->pos.x - 1;
  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height - 1;
  *color2 = tekgetpixel(my_st->pix, &pos);
  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height - 2;
  pos.x = my_player->pos.x - 2;
  *color3 = tekgetpixel(my_st->pix, &pos);
  return (color);
}

void			move_right(t_player *my_player, t_struct *my_st)
{
  int			collid;
  unsigned int		color;
  unsigned int		color2;
  unsigned int		color3;

  my_player->my_idx = 0;
  collid = FALSE;
  if (my_player->move_r == TRUE)
    {
      while (my_player->my_idx < my_player->move_speed)
	{
	  color = color_tests(&color2, &color3, my_player, my_st);
	  if ((color >= 0xFF000000 - 0x00BBBBBB && color <= 0xFF000000
	       + 0x00BBBBBB) || my_player->pos.x + my_player->player_img[0]->
	      clipable.clip_width > my_st->pix->clipable.clip_width - 20)
	    collid = TRUE;
	  if ((color2 >= 0xFF000000 - 0x00BBBBBB && color2 <= 0xFF000000
	       + 0x00BBBBBB) && !(color3 >= 0xFF000000 - 0x00BBBBBB && color3
				  <= 0xFF000000 + 0x00BBBBBB))
	    my_player->pos.y -= 2;
	}
      if (collid == FALSE)
	my_player->pos.x += my_player->move_speed;
    }
}

void			move_left(t_player *my_player, t_struct *my_st)
{
  int			collid;
  unsigned int		color;
  unsigned int		color2;
  unsigned int		color3;

  my_player->my_idx = 0;
  collid = FALSE;
  if (my_player->move_l == TRUE)
    {
      while (my_player->my_idx < my_player->move_speed)
	{
	  color = color_tests_left(&color2, &color3, my_player, my_st);
	  if ((color >= 0xFF000000 - 0x00BBBBBB && color <= 0xFF000000
	       + 0x00BBBBBB) || my_player->pos.x < 220)
	    collid = TRUE;
	  if ((color2 >= 0xFF000000 - 0x00BBBBBB && color2 <= 0xFF000000
	       + 0x00BBBBBB) && !(color3 >= 0xFF000000 - 0x00BBBBBB && color3
				  <= 0xFF000000 + 0x00BBBBBB))
	    my_player->pos.y -= 2;
	}
      if (collid == FALSE)
	my_player->pos.x -= my_player->move_speed;
    }
}
