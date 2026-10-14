/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 14:31:54 by arendo            #+#    #+#             */
/*   Updated: 2026/10/10 22:26:41 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	set_check(char c, char const *set)
{
	size_t	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

static size_t	get_len(char const *s1, char const *set, size_t *s, size_t *e)
{
	size_t	i;

	i = 0;
	while (s1[i] && set_check(s1[i], set))
		i++;
	*s = i;
	while (s1[i])
		i++;
	if (!i)
		return (0);
	i--;
	while (i > 0 && set_check(s1[i], set))
		i--;
	*e = i;
	if (*s > *e)
		return (0);
	return ((*e) - (*s) + 1);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	size;
	size_t	i;
	size_t	start;
	size_t	end;
	char	*result;

	if (!s1 || !set)
		return (NULL);
	size = get_len(s1, set, &start, &end);
	result = malloc(size + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (i < size)
	{
		result[i] = s1[start + i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

/*#include <stdio.h>
int main(void)
{
	char str[] = "abbhaaahcc";
	printf("%s\n", ft_strtrim(str, "abc"));
	return (0);
}*/
