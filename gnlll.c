#include "get_next_line.h"

static size_t	ft_strlen(const char *s)
{
	size_t i = 0;
	while (s && s[i])
		i++;
	return i;
}

static char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return NULL;
	while (*s && *s != (char)c)
		s++;
	return (*s == (char)c) ? (char *)s : NULL;
}

static char	*ft_strjoin_free(char *s1, const char *s2, size_t n)
{
	size_t len1 = ft_strlen(s1);
	char *res = malloc(len1 + n + 1);
	if (!res)
		return (free(s1), NULL);
	for (size_t i = 0; i < len1; i++)
		res[i] = s1[i];
	for (size_t i = 0; i < n; i++)
		res[len1 + i] = s2[i];
	res[len1 + n] = 0;
	free(s1);
	return res;
}

char	*get_next_line(int fd)
{
	static char buf[BUFFER_SIZE + 1];
	char	*line = NULL;
	char	*nl;
	ssize_t	bytes;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return NULL;
	while (!(nl = ft_strchr(buf, '\n')))
	{
		line = ft_strjoin_free(line, buf, ft_strlen(buf));
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes <= 0)
			return (bytes < 0 ? free(line), NULL : line);
		buf[bytes] = 0;
	}
	line = ft_strjoin_free(line, buf, nl - buf + 1);
	ft_memmove(buf, nl + 1, ft_strlen(nl + 1) + 1);
	return line;
}
