/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maouinat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 22:19:11 by maouinat          #+#    #+#             */
/*   Updated: 2025/11/03 22:19:51 by maouinat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static void	copy_joined_strings(char *dest, char *s1, char *s2)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		dest[i + j] = s2[j];
		j++;
	}
	dest[i + j] = '\0';
}

static char	*ft_strjoin(char *s1, char *s2)
{
	char	*str;
	size_t	ls1;
	size_t	ls2;

	if (!s1)
		return (ft_strdup(s2));
	ls1 = ft_strlen(s1);
	ls2 = ft_strlen(s2);
	str = malloc((ls1 + ls2 + 1) * sizeof(char));
	if (!str)
		return (NULL);
	copy_joined_strings(str, s1, s2);
	free(s1);
	return (str);
}

static char	*cut_line(char *arr, char c)
{
	char	*line;
	int		i;
	int		j;

	if (!arr)
		return (NULL);
	i = 0;
	while (arr[i] && arr[i] != c)
		i++;
	if (arr[i] == c)
		i++;
	line = malloc((i + 1) * sizeof(char));
	j = 0;
	while (i > j)
	{
		line[j] = arr[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*read_and_accumulate(int fd, char **buffer, char *arr)
{
	int	n;

	n = 0;
	if ((*buffer)[0] != '\0')
		arr = ft_strjoin(arr, *buffer);
	while (!ft_strchr(*buffer, '\n'))
	{
		n = read(fd, *buffer, BUFFER_SIZE);
		if (n <= 0)
		{
			free(*buffer);
			*buffer = NULL;
			return (arr);
		}
		(*buffer)[n] = '\0';
		arr = ft_strjoin(arr, *buffer);
	}
	return (arr);
}

char	*get_next_line(int fd)
{
	static char	*buffer[1024];
	char		*arr;
	char		*line;

	arr = NULL;
	if (BUFFER_SIZE <= 0 || fd < 0 || fd >= 1024)
		return (NULL);
	if (!buffer[fd])
	{
		buffer[fd] = malloc((BUFFER_SIZE + 1) * sizeof(char));
		if (!buffer[fd])
			return (NULL);
		buffer[fd][0] = '\0';
	}
	arr = read_and_accumulate(fd, &buffer[fd], arr);
	if (!arr)
		return (NULL);
	line = cut_line(arr, '\n');
	free(arr);
	if (buffer[fd])
		fix_buffer(buffer[fd]);
	return (line);
}
