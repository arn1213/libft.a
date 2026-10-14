/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 11:38:20 by arendo            #+#    #+#             */
/*   Updated: 2026/10/12 15:50:49 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*buf;
	size_t			total_size;
	size_t			i;

	if (!nmemb || !size)
		return (malloc(1));
	if (SIZE_MAX / size < nmemb)
		return (NULL);
	total_size = nmemb * size;
	i = 0;
	buf = malloc(total_size);
	if (!buf)
		return (NULL);
	while (i < total_size)
	{
		buf[i] = 0;
		i++;
	}
	return (buf);
}

/*#include <stdio.h>

int main(void)
{
	char *str;

	str = calloc(0, 10);
	str[2] = '\0';
	printf("%s\n", str);
	return (0);
}*/
