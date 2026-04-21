/*
** background.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:42:20 2016 XXXXXX
** Last update Tue Jan 26 10:42:22 2016 XXXXXX
*/

#include "lapin.h"
#include "my_header.h"

void			init_values(t_color_fill *col_fill, size_t color,
				    TBX *pix)
{
  col_fill->j = 0;
  col_fill->ini_cols.full = color;
  col_fill->col = pix->pixels;
  col_fill->width = pix->clipable.clip_width;
  col_fill->height = pix->clipable.clip_height;
  col_fill->step_r = (double)col_fill->ini_cols.argb[0]
    / (double)(col_fill->width);
  col_fill->step_g = (double)col_fill->ini_cols.argb[1]
    / (double)(col_fill->width);
  col_fill->step_b = (double)col_fill->ini_cols.argb[2]
    / (double)(col_fill->width);
  col_fill->step_w_r = (double)(255 - col_fill->ini_cols.argb[0])
    / (double)col_fill->width;
  col_fill->step_w_g = (double)(255 - col_fill->ini_cols.argb[1])
    / (double)col_fill->width;
  col_fill->step_w_b = (double)(255 - col_fill->ini_cols.argb[2])
    / (double)col_fill->width;
}

void			add_colors(t_color_fill *col_fill)
{
  col_fill->cols.argb[0] = (int)col_fill->real_r;
  col_fill->cols.argb[1] = (int)col_fill->real_g;
  col_fill->cols.argb[2] = (int)col_fill->real_b;
  col_fill->col[col_fill->j * col_fill->width + col_fill->i]
    = col_fill->cols.full;
}

void			colors_fill(TBX *pix, size_t color)
{
  t_color_fill		col_fill;

  init_values(&col_fill, color, pix);
  while (++col_fill.j <= col_fill.height)
    {
      col_fill.i = -1;
      col_fill.cols.full = BLACK;
      col_fill.real_r = 0;
      col_fill.real_g = 0;
      col_fill.real_b = 0;
      col_fill.a = 1;
      while (++col_fill.i <= col_fill.width)
	{
	  add_colors(&col_fill);
	  if (col_fill.real_r < 255)
	    col_fill.real_r = col_fill.real_r + col_fill.step_r;
	  if (col_fill.real_g < 255)
	    col_fill.real_g = col_fill.real_g + col_fill.step_g;
	  if (col_fill.real_b < 255)
	    col_fill.real_b = col_fill.real_b + col_fill.step_b;
	}
      col_fill.i = -1;
    }
  col_fill.j = col_fill.height - col_fill.height / 4;
  colors_fill_white(color, col_fill);
}

void			colors_fill_white(size_t color, t_color_fill col_fill)
{
  while (++col_fill.j <= col_fill.height)
    {
      col_fill.i = -1;
      col_fill.cols.full = color;
      col_fill.real_r = col_fill.cols.argb[0];
      col_fill.real_g = col_fill.cols.argb[1];
      col_fill.real_b = col_fill.cols.argb[2];
      col_fill.a = 1;
      while (++col_fill.i <= col_fill.width)
	{
	  col_fill.cols.argb[0] = (int)col_fill.real_r;
	  col_fill.cols.argb[1] = (int)col_fill.real_g;
	  col_fill.cols.argb[2] = (int)col_fill.real_b;
	  col_fill.col[col_fill.j * col_fill.width + col_fill.i] =
	    col_fill.cols.full;
	  if (col_fill.real_r < 255)
	    col_fill.real_r = col_fill.real_r + col_fill.step_w_r;
	  if (col_fill.real_g < 255)
	    col_fill.real_g = col_fill.real_g + col_fill.step_w_g;
	  if (col_fill.real_b < 255)
	    col_fill.real_b = col_fill.real_b + col_fill.step_w_b;
	}
      col_fill.i = -1;
    }
}
