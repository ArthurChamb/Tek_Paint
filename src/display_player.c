/*
** display_player.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Sun Jan 24 23:57:31 2016 XXXXXX
** Last update Wed Jan 27 03:30:37 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			blit_player(t_struct *my_st)
{
  t_player		*my_player;
  int			img;

  my_player = my_st->player;
  player_moves(my_player, my_st);
  img = ((my_player->move_r == TRUE || my_player->move_l == TRUE)
	 && my_player->jumping == FALSE) ? IMG_RUN : IMG;
  if (my_player->img < img + my_player->direction
      && my_player->jumping == FALSE && my_player->jump == FALSE)
    {
      bunny_blit(&my_st->win->buffer, &my_player->player_img
		 [my_player->img]->clipable, &my_player->pos);
      (my_player->img_index < 5) ? (my_player->img_index++) :
	((my_player->img++), (my_player->img_index = 0));
    }
  else
    {
      if (my_player->jumping == FALSE && my_player->jump == FALSE)
	my_player->img = 0 + my_player->direction;
      if (my_player->crouch == 1 && my_player->move_r == FALSE
	  && my_player->move_l == FALSE)
	my_player->img = 6;
      bunny_blit(&my_st->win->buffer, &my_player->player_img[my_player->img]->
		 clipable, &my_player->pos);
    }
}
