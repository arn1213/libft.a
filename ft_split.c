/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 16:14:49 by arendo            #+#    #+#             */
/*   Updated: 2026/10/10 22:27:08 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i])
		{
			count++;
			while (s[i] && s[i] != c)
				i++;
		}
	}
	return (count);
}

static size_t	word_len(char const *s, char c)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

static	void	ft_free(size_t	i, char **result)
{
	while (1)
	{
		free(result[i]);
		if (!i)
			break ;
		i--;
	}
	free(result);
}

static char const	*put_in(char **result, char const *s, char c, size_t i)
{
	size_t	j;

	j = 0;
	while (*s && *s == c)
		s++;
	result[i] = malloc(sizeof(char) * (word_len(s, c) + 1));
	if (!result[i])
		return (NULL);
	while (*s && *s != c)
	{
		result[i][j] = *s;
		j++;
		s++;
	}
	result[i][j] = '\0';
	return (s);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	size_t	i;
	size_t	words;

	i = 0;
	if (!s)
		return (NULL);
	words = count_words(s, c);
	result = malloc(sizeof(char *) * (words + 1));
	if (!result)
		return (NULL);
	while (i < words)
	{
		s = put_in(result, s, c, i);
		if (!s)
		{
			ft_free(i, result);
			return (NULL);
		}
		i++;
	}
	result[i] = NULL;
	return (result);
}

/*#include <stdio.h>
int main(void)
{
	char str[] = "I,am,Ken,Suzuki";
	char **result = ft_split(str, ',');
	int	i = 0;
	while (i < 4)
	{
		printf("%s\n", result[i]);
		i++;
	}
	return (0);
}*/
