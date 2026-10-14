/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 12:26:10 by arendo            #+#    #+#             */
/*   Updated: 2026/10/10 22:25:25 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	len_check(size_t len, unsigned int start, char const *s)
{
	if (ft_strlen(&s[start]) < len)
		len = ft_strlen(&s[start]);
	return (len);
}

static void	put_in(char const *s, char *sub, unsigned int start, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;

	if (!s)
		return (NULL);
	if (ft_strlen(s) <= start)
	{
		sub = malloc(1);
		if (!sub)
			return (NULL);
		sub[0] = '\0';
		return (sub);
	}
	len = len_check(len, start, s);
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	put_in(s, sub, start, len);
	return (sub);
}

/*#include <stdio.h>
int main(void)
{
	char str[] = "abcdefghijk";
	printf("%s\n", ft_substr(str, 4, 3));
	return (0);
}*/
