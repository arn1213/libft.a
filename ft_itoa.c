/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 18:26:59 by arendo            #+#    #+#             */
/*   Updated: 2026/10/09 18:43:03 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	digit_count(long nb)
{
	size_t	count;

	count = 0;
	if (!nb)
		return (1);
	if (nb < 0)
		count++;
	while (nb)
	{
		nb /= 10;
		count++;
	}
	return (count);
}

static void	put_in(long nb, char *result, size_t digit)
{
	result[digit] = '\0';
	if (!nb)
	{
		result[0] = '0';
		return ;
	}
	if (nb < 0)
	{
		result[0] = '-';
		nb *= -1;
	}
	digit--;
	while (nb)
	{
		result[digit] = nb % 10 + '0';
		nb /= 10;
		digit--;
	}
}

char	*ft_itoa(int n)
{
	long	nb;
	char	*result;
	size_t	digit;

	nb = n;
	digit = digit_count(nb);
	result = malloc(sizeof(char) * (digit + 1));
	if (!result)
		return (NULL);
	put_in(nb, result, digit);
	return (result);
}

/*#include <stdio.h>
int main(void)
{
	printf("%s\n", ft_itoa(0));
	return (0);
}*/
