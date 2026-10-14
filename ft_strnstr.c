/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 14:57:42 by arendo            #+#    #+#             */
/*   Updated: 2026/10/09 12:22:49 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_locate(const char *big, const char *little)
{
	int	i;

	i = 0;
	while (little[i])
	{
		if (little[i] != big[i])
			return (0);
		i++;
	}
	return (1);
}

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	max;

	i = 0;
	if (!little[0])
		return ((char *)big);
	if (len < ft_strlen(little))
		return (NULL);
	max = len - ft_strlen(little) + 1;
	while (i < max && big[i])
	{
		if (ft_locate(&big[i], little))
			return ((char *)&big[i]);
		i++;
	}
	return (NULL);
}

/*#include <stdio.h>
int main(void)
{
	printf("%s\n", ft_strnstr("abcdefg", "cde", 5));
	return (0);
}*/
