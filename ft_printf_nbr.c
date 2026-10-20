/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_nbr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 10:40:28 by arendo            #+#    #+#             */
/*   Updated: 2026/10/20 18:08:15 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_digits(long long nbr)
{
	int			count;
	int			result;
	char		c;

	count = 0;
	if (nbr >= 10)
	{
		result = print_digits(nbr / 10);
		if (result == -1)
			return (-1);
		count += result;
	}
	c = (nbr % 10) + '0';
	if (print_char(c) == -1)
		return (-1);
	return (count + 1);
}

int	print_signed(int n)
{
	long long	nbr;
	int			result;
	int			count;

	nbr = n;
	count = 0;
	if (nbr < 0)
	{
		if (print_char('-') == -1)
			return (-1);
		count++;
		nbr *= -1;
	}
	result = print_digits(nbr);
	if (result == -1)
		return (-1);
	count += result;
	return (count);
}

int	print_unsigned(unsigned int nbr)
{
	return (print_digits(nbr));
}
