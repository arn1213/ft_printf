/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_char.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 10:39:28 by arendo            #+#    #+#             */
/*   Updated: 2026/10/20 18:24:17 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_char(int c)
{
	unsigned char	ch;
	ssize_t			count;

	ch = (unsigned char)c;
	count = write(1, &ch, 1);
	if (count != 1)
		return (-1);
	return (1);
}

int	print_str(const char *str)
{
	size_t	remaining;
	size_t	len;
	ssize_t	count;

	if (!str)
		str = "(null)";
	len = ft_strlen(str);
	remaining = len;
	if (len > INT_MAX)
		return (-1);
	while (remaining)
	{
		count = write(1, str, remaining);
		if (count <= 0)
			return (-1);
		str += count;
		remaining -= (size_t)count;
	}
	return (len);
}
