#include <unistd.h>

void    ft_swap(char *a, char *b)
{
    char tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

int ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return (i);
}

void    ft_putstr(char *str)
{
    int i = 0;
    while (str[i])
    {
        write(1, &str[i], 1);
        i++;
    }
    write(1, "\n", 1);
}

void    permute(char *str, int start, int end)
{
    int i;

    if (start == end)
    {
        ft_putstr(str);
        return ;
    }

    i = start;
    while (i <= end)
    {
        ft_swap(&str[start], &str[i]);       // choix : placer un caractère
        permute(str, start + 1, end);        // explore le reste
        ft_swap(&str[start], &str[i]);       // backtrack : remettre en place
        i++;
    }
}

int main(int argc, char **argv)
{
    int len;

    if (argc != 2)
        return (1);
    len = ft_strlen(argv[1]);
    if (len == 0)
        return (0);
    permute(argv[1], 0, len - 1);
    return (0);
}
