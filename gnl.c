#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#ifndef BUFFER_SIZE
#define BUFFER_SIZE 64
#endif//BUFFFER_SIZE
#define FGS_ERROR -2
#define FGS_EOF -1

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
	ft_strlcpy(ptr_re, ptr, size);
	free(ptr);
	return (ptr_re);
}
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char			*subs;
	unsigned int	i;

	i = 0;
	if (!s)
		return ((char *)malloc(1));
	if (len > strlento(s, '\0'))
		len = strlento(s, '\0');
	if (start > strlento(s, '\0') - 1)
		start = strlento(s, '\0');
	while (s[start + i] != '\0' && i < len)
		++i;
	subs = (char *)malloc(i + 1);
	if (subs)
	{
		ft_strlcpy(subs, &s[start], i + 1);
		subs[i + 1] = '\0';
		return (subs);
	}
	return (NULL);
}
/*
gnlの判別
\n　または　EOF
*/
/*
ファイル読み取り関数
fgetstr
RETURN:
error..-2
succssed..sz_read
EOF..-1
*/
ssize_t	fgetstr(const int fd, char *buf, size_t sz_offset)
{
	ssize_t sz_read;

	if (fd < 0)//fd error
		return (FGS_ERROR);
	sz_read = read(fd, buf + sz_offset, BUFFER_SIZE);
printf("In fgetstr\n");
printf ("	sz_read:%zu, fd:%d#", sz_read,fd);
	if (sz_read == -1)//read error.
		return (FGS_ERROR);
	else if (sz_read == 0)//end of file
		return (FGS_EOF);
	buf[sz_read + sz_offset] = '\0';
printf("	buf:(%s)#\n",buf);
	return (sz_read);
}

/*
ファイル走査関数
*/
bool	isc_ins(const char *s, const char c)
{
	size_t	i;

	if (!s)
		return (false);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			return (true);
		++i;
	}
	return (false);
}


char	*gnl(int fd)
{	
	static char	*buf_sum;
	char		*buf_enl;
	ssize_t		sz_read;
	ssize_t		sz_read_sum;
	static size_t		i_begin;
	
	if (fd < 0)
		return (NULL);
	buf_sum = malloc(BUFFER_SIZE + 1);
	if (!buf_sum)
		return (NULL);
	sz_read_sum = 0;
	i_begin	= 0;
	while (1)
	{
printf("In gnl\n");
		//buf_sum更新
		sz_read = fgetstr((const int)fd, buf_sum, sz_read_sum);
		printf("	buf_sum:%p (%s)",buf_sum,buf_sum);
		//エラーチェックfgetstr();
		if (sz_read == FGS_ERROR)
			return (free(buf_sum), NULL);
		else if (sz_read == FGS_EOF)
		{
			if (sz_read_sum == 0)
				return (free(buf_sum), NULL);
			//ファイルがすべての読み取られた　かつ　まだ改行があるbuf_sumの中に。
			buf_sum[sz_read_sum] = '\0';
		}
		//buf_sumの中に改行あり
		if (isc_ins(&buf_sum[i_begin], '\n'))
		{
			printf("	In isc_ins\n");
			buf_enl = ft_substr(&buf_sum[i_begin], 0, strlento(&buf_sum[i_begin], '\n') + 1);
			i_begin = strlento(&buf_sum[i_begin], '\n');
			printf("		buf_sum:%p (%s), buf_enl:%p (%s)\n",buf_sum,buf_sum,buf_enl, buf_enl);
			return (buf_enl);
		}
		sz_read_sum += sz_read;
		printf("	sz_r:%zu, sz_r_s:%zu\n",sz_read, sz_read_sum);
		//buf_sum長さ更新
		buf_sum = char_recalloc(buf_sum, sz_read_sum + BUFFER_SIZE);// (+1) is for nulltermination.
		if (!buf_sum)
			return (NULL);
	}
}

int main(void)
{
	int fd = open("test.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	printf("In main,opened. fd:%d#\n", fd);
	char *s0 = gnl(fd);
	printf("--------In main, gnl, s0:%p(%s)#\n", s0, s0);
	char *s1 = gnl(fd);
	printf("--------In main, gnl, s1:%p(%s)#\n", s1,s1);
	char *s2 = gnl(fd);
	printf("--------In main, gnl, s2:%p(%s)#\n", s2,s2);
	char *s3 = gnl(fd);
	printf("--------In main, gnl, s3:%p(%s)#\n", s3,s3);
	char *s4 = gnl(fd);
	printf("--------In main, gnl, s4:%p(%s)#\n", s4,s4);//must null
	
	printf("DONE\n");
	free(s0);
	free(s1);
	free(s2);
	free(s3);
	free(s4);
	

/*	while ((s1 = gnl(fd)) != NULL)
	{
		printf("In main#%s#\n", s1);
		free(s1);
	}
*/	
	close(fd);
	return (0);
}
