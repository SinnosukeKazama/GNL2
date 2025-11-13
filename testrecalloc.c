#include<stdio.h>
#include <stdlib.h>
size_t	strlento(const char *s, const char c)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			return (i);
		++i;
	}
	return (i);
}
size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	i = 0;
	if (size > 0)
	{
		while (src[i] != '\0' && i < size - 1)
		{
			dest[i] = src[i];
			++i;
		}
		dest[i] = '\0';
	}
	return (strlento(src, '\0'));
}
/*
更新前のサイズ
更新するサイズ

*/
char	*char_recalloc(char *ptr, size_t size)
{
	char	*ptr_re;
	size_t	i;

	if (!ptr)
		return (malloc(size * sizeof(char)));
	else if (ptr && size == 0)
		return (free(ptr), NULL);
	ptr_re = malloc(size * sizeof(char));
	if (!ptr_re)
		return (ptr);
	i = 0;
	while (i < size)
		ptr_re[i++] = '\0';
	ft_strlcpy(ptr_re, ptr, strlento(ptr, '\0') + 1);
	free(ptr);
	return (ptr_re);
}

int main(void)
{
	char s[] = "0123456789abcdefghijk";
	char *s1 = malloc(17);
	ft_strlcpy(s1, s, 17);
	s1[17] = '\0';
	printf("#%s\n", s1);

	s1 = char_recalloc(s1, 22);
	printf("after realloc:%s\n",s1);//ok
	
	ft_strlcpy(&s1[16], &s[16], strlento(&s[16], '\0') + 1);
	printf("after cpy:%s\n",s1);
	free(s1);
	return (0);
}
