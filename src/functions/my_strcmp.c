/*
** my_strcmp.c for  in /home/XXXXXX/rendu/Paint/gfx_tekpaint/src/fonctions
**
** Made by XXXXXX
** Login   <XXXXXX@epitech.net>
**
** Started on  Sun Jan 24 19:48:00 2016 XXXXXX
** Last update Sun Jan 24 19:48:08 2016 XXXXXX
*/

int	my_strcmp(const char *s1, char *s2)
{
  int	i;
  int	n2;

  i = 0;
  n2 = 0;
  while (s1[i] == s2[i] && s1[i] && s2[i])
    i = i + 1;
  if (s1[i] != s2[i])
    {
      if (s1[i] > s2[i])
	n2 = 1;
      else
	n2 = -1;
    }
  i = i + 1;
  return (n2);
}
