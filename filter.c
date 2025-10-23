#include "stdio.h"
#include "unistd.h"
#include "string.h"
#include "stdlib.h"

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif

int	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
int	ft_strncmp(char *s1, char *s2, int n)
{
	int	i;

	i = 0;
	if (n == 0)
		return (0);
    while (i < n)
    {
        if (s1[i] != s2[i])
            return (1);
        i++;
    }
    return (0);
}
void filter(int set, char *bad, char *everything)
{
    int i;
    int x;
    int max;

    i = 0;
    max = ft_strlen (everything);
    max -= set;
    while(i <= max)
    {
        x = 0;
        if (ft_strncmp(bad, everything + i, set) == 0)
        {
            while (x < set)
            {
                everything[i + x] = '*';
                x++;
            }
            i+=set;
        }
        else
            i++;
    }
}
int main(int argc, char *argv[])
{
    int x;
    char    buffer[BUFFER_SIZE];
    char    *everything;
    int total;
    int last_total = 0;

    
    if (argc != 2)
        return (1);
    total = 0;
    everything = malloc(sizeof (char));
    if (!everything)
        return (1);
    x = 1;
    while (x != 0)
    {
        x = read (2, buffer, BUFFER_SIZE);
        total = total + x;
        everything = realloc (everything, (sizeof(char) * total + 1));
        if (!everything)
            return (1);
        everything[total] = '\0';
        memcpy(everything + total - x, buffer, x);
        if (everything[total - 1] == '\n')
        {
            filter(ft_strlen(argv[1]), argv[1], everything);
            printf("%s", everything + last_total);
            last_total = total;
        }
    }
}