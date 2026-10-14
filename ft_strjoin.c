/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 13:17:55 by arendo            #+#    #+#             */
/*   Updated: 2026/10/10 22:25:53 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	put_in(char	*result, char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;

	j = 0;
	i = 0;
	while (s1[j])
	{
		result[i] = s1[j];
		i++;
		j++;
	}
	j = 0;
	while (s2[j])
	{
		result[i] = s2[j];
		i++;
		j++;
	}
	result[i] = '\0';
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len;
	char	*result;

	if (!s1 || !s2)
		return (NULL);
	len = ft_strlen(s1) + ft_strlen(s2);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	put_in(result, s1, s2);
	return (result);
}

/*#include <stdio.h>
int main(void)
{
	char s1[] = "abc";
	char s2[] = "defg";

	printf("%s\n", ft_strjoin(s1, s2));
	return (0);
}*/
