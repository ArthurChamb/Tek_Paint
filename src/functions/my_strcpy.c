/*
** my_strcpy.c for  in /home/XXXXXX/rendu/Infographie/Paint/gfx_tekpaint
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Tue Jan 26 10:45:06 2016 XXXXXX
** Last update Tue Jan 26 10:45:07 2016 XXXXXX
*/

void			my_strcpy(char *dest, char *src)
{
  int			i;

  i = 0;
  while (src[i])
    {
      dest[i] = src[i];
      i++;
    }
  dest[i] = 0;
}
