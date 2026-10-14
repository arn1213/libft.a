/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 17:56:22 by arendo            #+#    #+#             */
/*   Updated: 2026/10/09 12:22:08 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	d_size;
	size_t	s_size;

	i = 0;
	j = 0;
	while (i < size && dst[i])
		i++;
	d_size = i;
	s_size = ft_strlen(src);
	if (d_size == size)
		return (d_size + s_size);
	while (i < size - 1 && src[j])
	{
		dst[i] = src[j];
		i++;
		j++;
	}
	dst[i] = '\0';
	return (d_size + s_size);
}
