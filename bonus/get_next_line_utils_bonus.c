/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maouinat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 22:20:37 by maouinat          #+#    #+#             */
/*   Updated: 2025/11/03 22:20:44 by maouinat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h" 

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(const char *s)
{
	char	*alc;
	int		i;
	int		j;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
		i++;
	alc = malloc((i + 1) * sizeof(char));
	if (!alc)
		return (NULL);
	j = 0;
	while (j < i)
	{
		alc[j] = s[j];
		j++;
	}
	alc[j] = '\0';
	return (alc);
}

int	ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == (unsigned char)c)
		{
			return (1);
		}
		i++;
	}
	if ((unsigned char)c == '\0')
	{
		return (1);
	}
	return (0);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	const unsigned char	*s;
	unsigned char		*d;
	size_t				i;

	i = 0;
	s = (const unsigned char *)src;
	d = (unsigned char *)dest;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	d[n] = '\0';
	return (dest);
}

void	fix_buffer(char *arr)
{
	int	i;
	int	s;

	if (!arr)
		return ;
	i = 0;
	while (arr[i] && arr[i] != '\n')
		i++;
	if (arr[i] == '\n')
		i++;
	s = ft_strlen(&arr[i]);
	ft_memcpy(arr, &arr[i], s);
}
