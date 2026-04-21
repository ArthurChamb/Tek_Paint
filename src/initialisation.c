/*
** initialisation.c for  in /home/XXXXXX/rendu/Paint/gfx_tekpaint/src
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:00:17 2016 XXXXXX
** Last update Wed Jan 27 08:16:13 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

int			init_others(t_struct *my_st)
{
  my_st->line_pos[0].x = -1;
  my_st->line_pos[0].y = 0;
  my_st->line_pos[1].x = 0;
  my_st->line_pos[1].y = 0;
  my_st->color_pos.x = 10;
  my_st->color_pos.y = 120;
  my_st->lock = 97;
  my_st->mario = 0;
  if ((my_st->tools[10] = load_bitmap("images/load.bmp")) == NULL
      || (my_st->tools[11] = load_bitmap("images/mario.bmp")) == NULL
      || (my_st->tools[12] = load_bitmap("images/reverse.bmp")) == NULL
      || (my_st->tools[13] = load_bitmap("images/eraser.bmp")) == NULL
      || (my_st->options[0] = load_bitmap("images/fleche_h.bmp")) == NULL
      || (my_st->options[1] = load_bitmap("images/fleche_b.bmp")) == NULL
      || (my_st->font_pix = load_bitmap("images/font.bmp")) == NULL
      || (my_st->header = load_bitmap("images/header.bmp")) == NULL
      || (my_st->lefter = load_bitmap("images/left.bmp")) == NULL)
    return (EXIT_ON_ERROR);
  my_st->nb_letter = 0;
  my_st->letter.l_pos.y = 0;
  my_st->letter.p_pos.y = 400;
  if ((my_st->music = bunny_load_music("ressources/mario.ogg")) == NULL)
    return (EXIT_ON_ERROR);
  return (GO_ON);
}

void			init_pos(t_struct *my_st)
{
  init_save(my_st);
  my_st->lefter_pos->x = 0;
  my_st->lefter_pos->y = 104;
  my_st->tmp_saved = 0;
  my_st->tool_pos[8].x = 620;
  my_st->tool_pos[8].y = 20;
  my_st->tool_pos[9].x = 690;
  my_st->tool_pos[9].y = 20;
  my_st->tool_pos[10].x = 760;
  my_st->tool_pos[10].y = 20;
  my_st->tool_pos[11].x = 830;
  my_st->tool_pos[11].y = 20;
  my_st->tool_pos[12].x = 900;
  my_st->tool_pos[12].y = 20;
  my_st->tool_pos[13].x = 200;
  my_st->tool_pos[13].y = 20;
  my_st->option_pos[0].x = 10;
  my_st->option_pos[0].y = 25;
  my_st->option_pos[1].x = 10;
  my_st->option_pos[1].y = 48;
  my_st->all_colors_pos.x = 0;
  my_st->all_colors_pos.y = 0;
  my_st->select_nbr = 0;
}

int			init_var(t_struct *my_st)
{
  my_st->line_start = 0;
  my_st->show_tools = 0;
  my_st->palette_color = RED;
  my_st->show_color = 0;
  my_st->started = 0;
  my_st->started_color = 0;
  my_st->mouse_pos = bunny_get_mouse_position();
  my_st->color.full = BLACK;
  my_st->color2.full = WHITE;
  my_st->win = bunny_start(1024, 800, 0, "tekpaint");
  my_st->pix = bunny_new_pixelarray(1024, 980);
  if ((my_st->pix_color = bunny_new_pixelarray(150, 180)) == NULL
      || (my_st->tmp_line_pix =
	  bunny_new_pixelarray(my_st->pix->clipable.clip_width,
			       my_st->pix->clipable.clip_width)) == NULL)
    return (EXIT_ON_ERROR);
  my_st->tool = 0;
  my_st->last_tool = 0;
  my_st->click = 0;
  my_st->brush_size = 2;
  my_st->option = -1;
  if (init_others(my_st) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  return (GO_ON);
}

int			init_tools(t_struct *my_st)
{
  my_st->all_colors = bunny_new_pixelarray(150, 25);
  my_st->white_colors = bunny_new_pixelarray(25, 180);
  stretch(my_st->all_colors, load_bitmap("images/palette.bmp"));
  my_st->tool_pos[0].x = 60;
  my_st->tool_pos[0].y = 20;
  my_st->tool_pos[1].x = 130;
  my_st->tool_pos[1].y = 20;
  my_st->tool_pos[2].x = -960;
  my_st->tool_pos[2].y = 20;
  my_st->tool_pos[3].x = 270;
  my_st->tool_pos[3].y = 20;
  my_st->tool_pos[4].x = 340;
  init_pos(my_st);
  if ((my_st->file = bunny_malloc(sizeof(char) * 1)) == NULL)
    return (EXIT_ON_ERROR);
  my_st->file[0] = '\0';
  my_strcpy(&my_st->tmp[0], ".tmp.ytpa");
  init_other_pos(my_st);
  if (init_var(my_st) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  return (GO_ON);
}

int			init_struct(t_struct *my_st)
{
  if ((my_st->mouse_pos = bunny_malloc(sizeof(TBP))) == NULL
      || (my_st->lefter_pos = bunny_malloc(sizeof(TBP))) == NULL
      || (my_st->tools = bunny_malloc(sizeof(TBX *) * TOOL_NB)) == NULL
      || (my_st->options = bunny_malloc(sizeof(TBX *) * 2)) == NULL
      || (my_st->header = bunny_malloc(sizeof(TBX))) == NULL
      || (my_st->lefter = bunny_malloc(sizeof(TBX))) == NULL
      || (my_st->tools[0] = load_bitmap("images/brush_sq.bmp")) == NULL
      || (my_st->tools[1] = load_bitmap("images/bucket.bmp")) == NULL
      || (my_st->tools[2] = load_bitmap("images/pal_tool.bmp")) == NULL
      || (my_st->tools[3] = load_bitmap("images/line.bmp")) == NULL
      || (my_st->tools[4] = load_bitmap("images/brush_c.bmp")) == NULL
      || (my_st->tools[5] = load_bitmap("images/trash.bmp")) == NULL
      || (my_st->tools[6] = load_bitmap("images/brush_hz.bmp")) == NULL
      || (my_st->tools[7] = load_bitmap("images/brush_vt.bmp")) == NULL
      || (my_st->tools[8] = load_bitmap("images/dropper.bmp")) == NULL
      || (my_st->tools[9] = load_bitmap("images/save.bmp")) == NULL
      || (my_st->tool_pos = bunny_malloc(sizeof(TBP) * TOOL_NB)) == NULL
      || (my_st->tmp_line_pix = bunny_malloc(sizeof(TBX))) == NULL
      || (my_st->option_pos = bunny_malloc(sizeof(TBP) * 2)) == NULL)
    return (EXIT_ON_ERROR);
  init_letters(my_st);
  if (init_tools(my_st) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  back_fill(my_st->pix, WHITE);
  return (GO_ON);
}
