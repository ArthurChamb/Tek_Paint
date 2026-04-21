/*
** my_header.h for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 20:04:51 2016 XXXXXX
** Last update Wed Jan 27 08:14:05 2016 XXXXXX
*/

#ifndef MY_HEADER_H_
# define MY_HEADER_H_

# include "lapin.h"

# define TBP t_bunny_position
# define TBX t_bunny_pixelarray
# define TBW t_bunny_window
# define BISGF bunny_ini_scope_get_field
# define TOOL_NB 14
# define OPTION_NB 2
# define CURSOR 1
# define TRUE 1
# define FALSE 0
# define ALL_IMG 7
# define IMG 1
# define IMG_RUN 2

typedef struct		s_player
{
  int			crouch;
  int			my_idx;
  TBX			**player_img;
  char			*file[ALL_IMG];
  TBP			pos;
  int			img_index;
  int			img;
  int			move_r;
  int			move_l;
  int			direction;
  int			jump;
  int			jumping;
  double		jump_speed;
  double		move_speed;
  double		gravity_speed;
}			t_player;

typedef struct		s_color_fill
{
  unsigned int		*col;
  int			i;
  int			j;
  int			width;
  int			height;
  t_color		cols;
  t_color		ini_cols;
  double		step_r;
  double		step_g;
  double		step_b;
  double		step_w_r;
  double		step_w_g;
  double		step_w_b;
  double		real_r;
  double		real_g;
  double		real_b;
  int			k;
  int			a;
}			t_color_fill;

typedef struct		s_tab
{
  int			ax;
  int			ay;
  int			xi;
  int			yi;
  int			i;
  int			k;
  int			add;
  t_color		col;
}			t_tab;

typedef struct		s_bunny_square
{
  int			x;
  int			y;
  int			width;
  int			height;
}			t_bunny_square;

typedef struct			s_loadbmp
{
  int				fd;
  unsigned int			width;
  unsigned int			height;
  unsigned int			size;
  int				*pix_array;
  int				j;
  char				size_data[54];
  char				*buffer;
}				t_loadbmp;

typedef struct			s_letter
{
  int				width;
  int				height;
  TBP				p_pos;
  TBP				l_pos;
}				t_letter;

typedef struct			s_struct
{
  t_bunny_music			*music;
  int				mario;
  t_player			*player;
  int				lock;
  int				line_start;
  int				x;
  int				y;
  int				option;
  int				started;
  int				started_color;
  int				show_tools;
  int				show_color;
  int				brush_size;
  int				last_tool;
  int				tool;
  int				click;
  int				i;
  TBX				**tools;
  TBX				**options;
  TBX				*all_colors;
  TBX				*white_colors;
  TBP				all_colors_pos;
  TBP				*tool_pos;
  TBP				*option_pos;
  TBP				color_pos;
  TBP				line_pos[200];
  TBP				pos;
  TBX				*tmp_line_pix;
  TBX				*header;
  TBX				*lefter;
  TBP				*lefter_pos;
  TBX				*pix;
  TBX				*pixs;
  TBX				*pix_tools;
  TBX				*pix_color;
  TBX				*font_pix;
  t_bunny_window		*win;
  t_bunny_window		*tool_box;
  t_bunny_window		*color_box;
  t_color			color;
  t_color			colors;
  t_color			color2;
  t_color			to_replac;
  size_t			palette_color;
  char				*file;
  char				tmp[20];
  char				*type;
  char				**save;
  char				alph[27];
  t_letter			letter;
  int				tmp_saved;
  int				nb_save;
  int				select_nbr;
  int				nb_letter;
  const TBP			*mouse_pos;
  const char			*shape;
  const char			*datas[9];
}				t_struct;

int			my_strlen(char *);
void			depend_y(t_tab *, TBP *, int *, TBX *);
void			depend_x(t_tab *, TBP *, int *, TBX *);
int			display(TBP *, int *, t_color, TBX *);
void			stretch(TBX *, TBX *);
void			square(TBX *, TBX *, t_color *, TBP *);
void			tekline(TBX *, TBP *, t_color *);
void			tekbrush(TBX *, TBP *, t_color *);
void			tekpixel(TBX *, TBP *, t_color *);
t_bunny_response	main_loop(void *);
t_bunny_response	my_keyboard(t_bunny_event_state,
				    t_bunny_keysym, void *);
void			tekcircle(TBX *, TBP *, double, unsigned int);
unsigned int		tekgetpixel(TBX *, const TBP *);
void			colors_fill(TBX *, size_t);
void			back_fill(TBX *, size_t);
void			tmp_fill(TBX *, t_struct *);
TBX			*load_bitmap(const char *);
int			option_click(t_struct *);
int			tool_click(t_struct *);
void			tool_box_selection(t_struct *);
t_bunny_response	my_mouse(t_bunny_event_state,
				 t_bunny_mousebutton, void *);
void			start_tool_box(t_struct *);
void			close_tool_box(t_struct *);
void			start_color_box(t_struct *);
void			close_color_box(t_struct *);
int			init_struct(t_struct *);
int			init_tools(t_struct *);
void			blit_tools(t_struct *);
void			brush_option(t_struct *);
int			condition(t_struct *, int, int);
void			pinceau(t_struct *, int);
void			open_close_color(t_struct *);
void			open_close_tool(t_struct *);
void			blit_options(t_struct *);
int			tool_selection(t_struct *);
void			close_window(t_struct *);
void			paint_bucket(t_struct *);
int			fill(t_struct *, t_struct, int);
void			set_max_heap_size(size_t);
int			line(t_struct *);
void			tekcircle(TBX *, TBP *, double, unsigned int);
void			circle_brush(t_struct *);
void			change_pixel(t_color *, unsigned int, int);
void			init_alpha(t_struct *, unsigned int);
char			*my_strcpy(char *, char *);
int			save(t_struct *, int, int);
int			load(t_struct *, int);
int			init_player(t_player *);
void			init_player_alpha(t_player *);
void			set_player_alpha(t_struct *);
void			blit_player(t_struct *);
void			player_moves(t_player *, t_struct *);
void			move_left(t_player *, t_struct *);
void			move_right(t_player *, t_struct *);
void			colors_fill_white(size_t, t_color_fill);
void			tools_usage(t_struct *);
void			put_second_point_circle(t_struct *);
void			put_line_circle(t_struct *);
int			other_tool_selection(t_struct *);
int			make_let_struct(t_struct *, int);
int			font(t_struct *, t_letter *, int, int);
int			str_all(char *, char *, int, int);
char			*str_realloc(char *, int);
void			init_other_pos(t_struct *);
void			init_letters(t_struct *);
void			reverse(t_struct *);
int			condition(t_struct *, int, int);
void			squares(t_struct *);
int			str_all(char *, char *, int, int);
char			*str_realloc(char *, int);
int			init_save(t_struct *);
int			loading(t_struct *, int);
void			saving(t_struct *);
int			get_key(t_struct *, char);
void			print_lapin(t_struct *, char *);
int			good_save(t_struct *);
char			*save_path(t_struct *);
void			cancel_load(t_struct *);
void			init_loading(t_struct *, int *, int *);

#endif /* !MY_HEADER_H_ */
