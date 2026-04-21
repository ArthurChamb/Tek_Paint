##
## Makefile for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
##
## Made by XXXXXX
## Login   <XXXXXX@epitech.net>
##
## Started on  Tue Jan 26 20:05:38 2016 XXXXXX
## Last update Wed Jan 27 08:52:38 2016 XXXXXX
##

NAME		=	tekpaint

CC		=	gcc

LIB		=	-L/home/${USER}/.froot/lib/ \
			-llapin \
			-L/usr/local/lib \
			-lsfml-audio \
			-lsfml-graphics \
			-lsfml-window \
			-lsfml-system \
			-lstdc++ -ldl \
			-lm

SRC		=	src/main.c \
			src/saves.c \
			src/saves_end.c \
			src/display_player.c \
			src/tools_select.c \
			src/player_init.c \
			src/my_player.c \
			src/player_moves.c \
			src/functions/my_strcmp.c \
			src/functions/my_strlen.c \
			src/functions/my_strcpy.c \
			src/load_bitmap.c \
			src/stretch.c \
			src/tekgetpixel.c \
			src/tekline.c \
			src/tekpixel.c \
			src/alpha.c \
			src/initialisation.c \
			src/other_initialisations.c \
			src/mouse.c \
			src/background.c \
			src/back.c \
			src/keyboard.c \
			src/save.c \
			src/tools/pinceau.c \
			src/tools/tekbrush.c \
			src/font.c \
			src/tools/paintbucket.c \
			src/tools/blit_tools.c \
			src/tools/brush_options.c \
			src/tools/line.c \
			src/tools/circle_brush.c \
			src/tools/tools_usage.c \
			src/tools/line_circle.c \
			src/tools/reverse.c \
			src/tools/pinceau_full.c

OBJS		=	$(SRC:.c=.o)

CFLAGS		+=	-W -Wall -Werror -ansi -pedantic
CFLAGS		+=	-I/home/${USER}/.froot/include/
CFLAGS		+=	-I./include
CFLAGS		+=	-I/home/${USER}/.froot/include
CFLAGS		+=	-L/home/${USER}/.froot/lib

LDFLAGS		+=	$(LIB)

RM		=	rm -f

all		:	$(NAME)

$(NAME)		:	$(OBJS)
			$(CC) -o $(NAME) $(OBJS) $(LDFLAGS)

clean		:
			$(RM) $(OBJS)

fclean		:	clean
			$(RM) $(NAME)

re		:	fclean all

.PHONY		:	all clean fclean re
