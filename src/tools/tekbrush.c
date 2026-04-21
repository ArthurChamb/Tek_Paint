/*
** tekbrush.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:46:45 2016 XXXXXX
** Last update Tue Jan 26 10:46:49 2016 XXXXXX
*/

#include <math.h>
#include "my_header.h"
#include "lapin.h"

void			depend_y(t_tab *tab, TBP *pos, int *colors, TBX *pix)
{
  tab->add = tab->ax / 2;
  tab->k = 1;
  while (tab->k <= tab->ax)
    {
      pos[tab->i].x += tab->xi;
      tab->add += tab->ay;
      if (tab->add >= tab->ax)
	{
	  tab->add -= tab->ax;
	  pos[tab->i].y += tab->yi;
	}
      if (!((pos->x < 0) || pos->y < 0
	    || pos->x > pix->clipable.clip_width
	    || pos->y > pix->clipable.clip_height))
	colors[(pos[tab->i].y * pix->clipable.clip_width)
	       + pos[tab->i].x] = tab->col.full;
      tab->k++;
    }
}

void			depend_x(t_tab *tab, TBP *pos, int *colors, TBX *pix)
{
  tab->add = tab->ay / 2;
  tab->k = 1;
  while (tab->k <= tab->ay)
    {
      pos[tab->i].y += tab->yi;
      tab->add += tab->ax;
      if (tab->add >= tab->ay)
	{
	  tab->add -= tab->ay;
	  pos[tab->i].x += tab->xi;
	}
      if (!((pos->x < 0) || pos->y < 0
	    || pos->x > pix->clipable.clip_width
	    || pos->y > pix->clipable.clip_height))
	colors[(pos[tab->i].y * pix->clipable.clip_width)
	       + pos[tab->i].x] = tab->col.full;
      tab->k++;
    }
}

int			display(TBP *pos, int *colors, t_color color,
				TBX *pix)
{
  t_tab			tab;

  tab.i = 0;
  tab.col = color;
  tab.ax = pos[tab.i + 1].x - pos[tab.i].x;
  tab.ay = pos[tab.i + 1].y - pos[tab.i].y;
  tab.xi = (tab.ax > 0) ? 1 : -1;
  tab.yi = (tab.ay > 0) ? 1 : -1;
  tab.ax = (tab.ax < 0) ? -tab.ax : tab.ax;
  tab.ay = (tab.ay < 0) ? -tab.ay : tab.ay;
  if (!((pos->x < 0) || pos->y < 0
	|| pos->x > pix->clipable.clip_width
        || pos->y > pix->clipable.clip_height))
    colors[(pos[tab.i].y * pix->clipable.clip_width)
	   + pos[tab.i].x]
      = tab.col.full;
  if (tab.ax > tab.ay)
    depend_y(&tab, pos, colors, pix);
  else
    depend_x(&tab, pos, colors, pix);
  return (0);
}

void			tekbrush(TBX *pix, TBP *pos, t_color *color)
{
  int			*colors;

  colors = pix->pixels;
  display(pos, colors, *color, pix);
}
