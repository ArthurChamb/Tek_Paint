/*
** my_strlen.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Wed Jan 27 05:47:02 2016 XXXXXX
** Last update Wed Jan 27 05:47:28 2016 XXXXXX
*/

int			my_strlen(char *str)
{
  int			i;

  i = 0;
  while (str[i++]);
  return (i);
}
