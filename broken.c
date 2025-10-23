#include "get_next_line.h"

char *ft_strchr(char *s, int c)
{
    int i = 0;
    while (s[i] && s[i] != c)
        i++;
    if (s[i] == c)
        return s + i;
    else
        return NULL;
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
    int i;
    i = 0;
    while (i < n)
    {
        ((char*)dest)[i] = ((char*)src)[i];
        i++;
    }
    return dest;
}

size_t ft_strlen(char *s)
{
    size_t ret = 0;
    if (!s)
        return ret;
    while (*s)
    {
        s++;
        ret++;
    }
    return (ret);
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
    size_t size1 = ft_strlen(*s1);
    char *tmp = malloc(size2 + size1 + 1);
    if (!tmp)
        return 0;
    ft_memcpy(tmp, *s1, size1);
    ft_memcpy(tmp + size1, s2, size2);
    tmp[size1 + size2] = 0;
    free(*s1);
    *s1 = tmp;
    return 1;
}

int str_append_str(char **s1, char *s2)
{
    return str_append_mem(s1, s2, ft_strlen(s2));
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
    char *temp;
    if (dest == src)
        return dest;
    size_t i = 0;
    temp = malloc(sizeof (char) * n + 1);
    while (i < n)
    {
        temp[i] = ((char*)src)[i];
        i++;
    }
    temp[i] = '\0';
    i = 0;
    while (i < n)
    {
        ((char*)dest)[i] = temp[i];
        i++;
    }
    temp[i] = '\0';
    free(temp);
    return dest;
}

char *get_next_line(int fd)
{
    int i;
    int wed;
    i = 0;
    if (BUFFER_SIZE <= 0 && fd < 0)
        return NULL;
    int a;
    int read_ret = 1;
    a = 1;
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
    char *tmp = ft_strchr(b, '\n');
    while (read_ret && !tmp && (ft_strchr(b, '\n') == NULL || a))
    {
        a = 0;
        if (!str_append_str(&ret, b))
            return NULL;
        read_ret = read(fd, b, BUFFER_SIZE);
        if (read_ret == 0 && (ret && !ret[0]))
            return NULL;
        if (read_ret == -1)
            return NULL;
        b[read_ret] = 0;
    }
    if (read_ret == 0)
        return ret;
    if (!str_append_str(&ret, b))
    {
        free(ret);
        return NULL;
    }
    ft_memmove(b, ft_strchr(b, '\n') + 1, BUFFER_SIZE);
    while (ret[i] != '\n')
        i++;
    i++;
    ret[i] = '\0';
    return ret;
}
int main(void)
{
    char *test;
    int fd;

    fd = open("test.txt", O_RDONLY);
    test = get_next_line(fd);
    while (test)
    {
        printf("%s", test);
        test = get_next_line(fd);
    }
}