/*
** main.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:42:37 2016 XXXXXX
** Last update Wed Jan 27 08:15:38 2016 XXXXXX
*/

#include <math.h>
#include "lapin.h"
#include "my_header.h"

int			tool_selection(t_struct *my_st)
{
  tools_usage(my_st);
  if (my_st->tool == 5)
    {
      back_fill(my_st->pix, WHITE);
      my_st->tool = my_st->last_tool;
    }
  else if (my_st->tool == 3 || my_st->tool == 6 || my_st->tool == 7
	   || my_st->tool == 4)
    line(my_st);
  if (other_tool_selection(my_st) == EXIT_ON_ERROR)
    return (1);
  if (my_st->tool == 13)
    line(my_st);
  if (my_st->tool == 11)
    {
      bunny_sound_stop(my_st->music);
      bunny_sound_play(my_st->music);
      my_st->mario = 1;
      my_st->tool = my_st->last_tool;
    }
  return (0);
}

void			my_select_color(t_struct *my_st)
{
  TBP			pos;

  pos.x = my_st->mouse_pos->x - 10;
  pos.y = my_st->mouse_pos->y - 120;
  if (my_st->mouse_pos->y < 300 && my_st->mouse_pos->y > 145
      && my_st->mouse_pos->x > 10 && my_st->mouse_pos->x < 160)
    {
      if (my_st->click == 1)
	my_st->color.full = tekgetpixel(my_st->pix_color, &pos);
      else if (my_st->click == 2)
	my_st->color2.full = tekgetpixel(my_st->pix_color, &pos);
    }
  else if (my_st->click != 0 && my_st->mouse_pos->y < 145
	   && my_st->mouse_pos->y > 120 && my_st->mouse_pos->x > 10
	   && my_st->mouse_pos->x < 160)
    my_st->palette_color = tekgetpixel(my_st->all_colors, &pos);
}

t_bunny_response	main_loop(void *data)
{
  t_struct		*my_st;

  my_st = data;
  my_st->mouse_pos = bunny_get_mouse_position();
  brush_option(my_st);
  my_select_color(my_st);
  if (tool_selection(my_st) == 1)
    return (EXIT_ON_ERROR);
  bunny_blit(&my_st->win->buffer, &my_st->pix->clipable, NULL);
  if (my_st->line_start != 0 && my_st->tool == 3)
    bunny_blit(&my_st->win->buffer, &my_st->tmp_line_pix->clipable, NULL);
  bunny_blit(&my_st->win->buffer, &my_st->header->clipable, NULL);
  bunny_blit(&my_st->win->buffer, &my_st->lefter->clipable, my_st->lefter_pos);
  blit_tools(my_st);
  blit_options(my_st);
  colors_fill(my_st->pix_color, my_st->palette_color);
  if (my_st->mario != 0)
    blit_player(my_st);
  bunny_blit(&my_st->win->buffer, &my_st->pix_color->clipable,
	     &my_st->color_pos);
  bunny_blit(&my_st->win->buffer, &my_st->all_colors->clipable,
	     &my_st->color_pos);
  bunny_display(my_st->win);
  return (GO_ON);
}

void			my_free(t_struct *my_st)
{
  int			i;

  i = -1;
  while (my_st->save[++i])
    bunny_free(my_st->save[i]);
  bunny_sound_stop(my_st->music);
  bunny_delete_sound(my_st->music);
  bunny_delete_clipable(&my_st->pix->clipable);
  bunny_stop(my_st->win);
  bunny_free(my_st->tools);
  bunny_free(my_st->tool_pos);
  bunny_free(my_st->options);
  bunny_free(my_st->option_pos);
  bunny_free(my_st->tools);
  bunny_free(my_st->options);
}

int			main()
{
  t_struct		my_st;
  t_player		my_pl;
  int			i;

  set_max_heap_size(30);
  i = -1;
  if (init_struct(&my_st) == EXIT_ON_ERROR
      || init_player(&my_pl) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  if ((my_pl.player_img = bunny_malloc(sizeof(t_bunny_pixelarray *)
				       * ALL_IMG)) == NULL)
    return (1);
  while (++i < ALL_IMG)
    if ((my_pl.player_img[i] = load_bitmap(my_pl.file[i])) == NULL)
      return (1);
  init_player_alpha(&my_pl);
  my_st.player = &my_pl;
  bunny_sound_loop(my_st.music, 1);
  bunny_set_key_response((t_bunny_key)my_keyboard);
  bunny_set_click_response((t_bunny_click)my_mouse);
  bunny_set_loop_main_function((t_bunny_loop)main_loop);
  if (bunny_loop(my_st.win, 60, &my_st) == EXIT_ON_ERROR)
    return (EXIT_ON_ERROR);
  my_free(&my_st);
  return (0);
}
