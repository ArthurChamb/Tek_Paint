/*
** keyboard.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:31:47 2016 XXXXXX
** Last update Wed Jan 27 07:07:39 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			crouching(t_struct *my_st, t_bunny_event_state state,
				  t_bunny_keysym key)
{
  if (state == GO_DOWN && (key == BKS_DOWN || key == BKS_S))
    my_st->player->crouch = 1;
  else if (state == GO_UP && (key == BKS_DOWN || key == BKS_S))
    my_st->player->crouch = 0;
}

void			player_move(t_player *my_player, t_bunny_keysym key)
{
  if (key == BKS_RIGHT || key == BKS_D)
    {
      my_player->move_r = TRUE;
      my_player->move_l = FALSE;
      if (my_player->direction == 2)
	my_player->direction = 0;
      if (my_player->img > 1)
	my_player->img = 0;
    }
  if (key == BKS_LEFT || key == BKS_Q)
    {
      my_player->move_r = FALSE;
      my_player->move_l = TRUE;
      if (my_player->direction == 0)
	my_player->direction = 2;
      if (my_player->img < 2 || my_player->img > 3)
	my_player->img = 2;
    }
  if (key == BKS_UP || key == BKS_Z)
    {
      my_player->jumping = TRUE;
      (my_player->direction == 0) ? (my_player->img = 4)
	: (my_player->img = 5);
    }
}

void			state_up(t_bunny_event_state state, t_bunny_keysym key,
				 t_struct *my_st)
{
  if (state == GO_UP)
    {
      if (key == BKS_LEFT || key == BKS_Q)
	my_st->player->move_l = FALSE;
      if (key == BKS_RIGHT || key == BKS_D)
	my_st->player->move_r = FALSE;
    }
}

void			save_keys(t_bunny_keysym key, t_struct *my_st)
{
  if (key == BKS_DOWN && my_st->tool == 10 && my_st->select_nbr
      < my_st->nb_save - 1)
    my_st->select_nbr++;
  if (key == BKS_UP && my_st->tool == 10 && my_st->select_nbr >= 0)
    my_st->select_nbr--;
  if (key == BKS_RETURN && my_st->tool == 10)
    {
      my_st->tmp_saved = 0;
      if (my_st->select_nbr == -1)
	load(my_st, 1);
      else
	load(my_st, 0);
      my_st->tool = my_st->last_tool;
    }
  if (key == BKS_RETURN && my_st->tool == 9)
    {
      load(my_st, 1);
      save(my_st, 0, 100);
      my_st->tmp_saved = 0;
      my_st->tool = my_st->last_tool;
    }
  if ((key + 97) >= 97 && (key + 97) <= 122 && my_st->tool == 9)
    get_key(my_st, key + 97);
}

t_bunny_response	my_keyboard(t_bunny_event_state state,
				    t_bunny_keysym key, void *data)
{
  t_struct		*my_st;

  my_st = data;
  crouching(my_st, state, key);
  if (state == GO_DOWN && my_st->click == 0)
    {
      player_move(my_st->player, key);
      if (key == BKS_LSHIFT)
	my_st->lock = (my_st->lock == 97) ? 65 : 97;
      if (key == BKS_ESCAPE)
	return (EXIT_ON_SUCCESS);
      if ((key + 97) >= 97 && (key + 97) <= 122)
	{
	  make_let_struct(my_st, (int)(key + 97));
	  font(my_st, &my_st->letter, my_st->letter.p_pos.x,
	       my_st->letter.p_pos.y);
	}
      save_keys(key, my_st);
    }
  state_up(state, key, my_st);
  return (GO_ON);
}
