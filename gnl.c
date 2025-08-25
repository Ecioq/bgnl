/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: side-boe <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 10:03:25 by side-boe          #+#    #+#             */
/*   Updated: 2025/08/22 10:11:19 by side-boe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

#define BUFFER_SIZE 10

char	*ft_strchr(char *s, int c)
{
	while(*s)
	{
		if (*s == (char)c)
			return (s);
		s++;
	}
	return (NULL);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char *d;
	const unsigned char *s;
	int i = 0;

	d = (unsigned char *)dest;
	s = (const unsigned char *)src;

	if ((!dest || !src) && n > 0)
		return (NULL);
	while(i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (d);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char *d;
	const unsigned char *s;

	d = (unsigned char *)dest;
	s = (const unsigned char *)src;

	if ((!dest || !src) && n > 0)
		return (NULL);
	if ((dest == src) || n == 0)
		return (dest);
	if (d < s)
	{
		while(n--)
			*d++ = *s++;
	}
	else
	{
		d += n;
		s += n;
		while(n--)
			*(--d) = *(--s);
	}
	return (dest);
}

size_t ft_strlen(char *s)
{
    size_t ret = 0;
	if (!s)
		return (0);
    while(s[ret])
        ret++;
    return(ret);
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
    size_t size1 = ft_strlen(*s1);
    char *tmp = malloc(size2 + size1 + 1);
    if (!tmp)
        return (0);
	if (*s1)
    	ft_memcpy(tmp, *s1, size1);
    ft_memcpy(tmp + size1, s2, size2);
    tmp[size1 + size2] = '\0';
    free(*s1);
    *s1 = tmp;
    return (1);
}

int str_append_str(char **s1, char *s2)
{
    return(str_append_mem(s1, s2, ft_strlen(s2)));
}

char	*get_next_line(int fd)
{
	static char buffer[BUFFER_SIZE + 1];
	char	*line = NULL;
	char	*newline;
	int		bytes_read;

	//buffer en fd check fuck off
	while(1)
	{
		if(*buffer)
		{
			newline = ft_strchr(buffer, '\n');
			if(newline)
			{
				if(!str_append_mem(&line, buffer, (newline - buffer) + 1))
				{
					free(line);
					return (NULL);
				}
				ft_memmove(buffer, newline + 1, ft_strlen(newline));
				return (line);
			}
			if(!str_append_str(&line, buffer))
			{
				free(line);
				return (NULL);
			}
			*buffer = '\0';
		}
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
			return (line);
		buffer[bytes_read] = '\0';
	}
}

int main()
{
	int fd;
	char *line;

	fd = open("tekst.txt", O_RDONLY);
	while((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	free(line);
}
