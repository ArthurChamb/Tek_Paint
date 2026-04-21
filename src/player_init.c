/*
** player_init.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint/src
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Mon Jan 18 01:18:59 2016 XXXXXX
** Last update Wed Jan 27 03:23:44 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			load_player(t_player *my_player)
{
  int			i;

  i = -1;
  my_player->file[0] = "images/mario/mario_run/mario_1.bmp";
  my_player->file[1] = "images/mario/mario_run/mario_2.bmp";
  my_player->file[2] = "images/mario/mario_run/mario_1_l.bmp";
  my_player->file[3] = "images/mario/mario_run/mario_2_l.bmp";
  my_player->file[4] = "images/mario/mario_jump/mario_1.bmp";
  my_player->file[5] = "images/mario/mario_jump/mario_1_l.bmp";
  my_player->file[6] = "images/mario/mario_crouch/mario_1.bmp";
  if ((my_player->player_img = bunny_malloc(sizeof(TBP *)
					    * ALL_IMG)) == NULL)
    return (1);
  while (++i < ALL_IMG)
    if ((my_player->player_img[i] = load_bitmap(my_player->file[i])) == NULL)
      return (1);
  return (0);
}

int			init_player(t_player *my_player)
{
  my_player->crouch = 0;
  my_player->jump = 0;
  my_player->jumping = 0;
  my_player->jump_speed = 25;
  my_player->gravity_speed = 0.1;
  my_player->direction = 0;
  my_player->move_speed = 3;
  my_player->move_r = 0;
  my_player->move_l = 0;
  my_player->pos.x = 400;
  my_player->pos.y = 500;
  my_player->img = 0;
  my_player->img_index = 0;
  if (load_player(my_player) == 1)
    return (EXIT_ON_ERROR);
  return (GO_ON);
}
