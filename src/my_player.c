/*
** my_player.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:42:45 2016 XXXXXX
** Last update Wed Jan 27 03:48:46 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			collision(t_player *my_player, t_struct *my_st)
{
  TBP			pos;
  int			i;
  unsigned int		color;

  i = 0;
  pos.x = my_player->pos.x + my_player->player_img[0]->clipable.clip_width / 2;
  pos.y = my_player->pos.y + my_player->player_img[0]->clipable.clip_height + 1;
  while (i < my_player->gravity_speed)
    {
      pos.y = my_player->pos.y
	+ my_player->player_img[0]->clipable.clip_height + i++;
      color = tekgetpixel(my_st->pix, &pos);
      if ((color >= 0xFF000000 - 0x00BBBBBB && color <= 0xFF000000 + 0x00BBBBBB)
	  || pos.y > my_st->pix->clipable.clip_height - 200)
	return (TRUE);
    }
  return (FALSE);
}

void			gravity(t_player *my_player, t_struct *my_st)
{
  if (my_player->gravity_speed < 30)
    my_player->gravity_speed += 0.3;
  if (my_player->jumping == FALSE)
    {
      if (collision(my_player, my_st) == FALSE
	  || (my_player->crouch == 1 && my_player->pos.y
	      < my_st->pix->clipable.clip_height - 230))
	my_player->pos.y += my_player->gravity_speed;
      else
	{
	  my_player->gravity_speed = 1;
	  my_player->jump = FALSE;
	  my_player->jumping = FALSE;
	  my_player->jump_speed = 20;
	}
    }
}

void			jump(t_player *my_player)
{
  if (my_player->jump == FALSE)
    my_player->jump = TRUE;
  if (my_player->jump == TRUE && my_player->jumping == TRUE)
    {
      if (my_player->jump_speed > 0)
	{
	  my_player->pos.y -= my_player->jump_speed;
	  my_player->jump_speed -= 2;
	}
      else
	my_player->jumping = FALSE;
    }
}

void			player_moves(t_player *my_player, t_struct *my_st)
{
  jump(my_player);
  gravity(my_player, my_st);
  move_right(my_player, my_st);
  move_left(my_player, my_st);
  set_player_alpha(my_st);
}
