/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_ptr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 10:43:58 by arendo            #+#    #+#             */
/*   Updated: 2026/10/20 18:15:24 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_ptr_hex(uintptr_t addr)
{
	const char	*hex;
	int			result;

	hex = "0123456789abcdef";
	result = 0;
	if (addr >= 16)
	{
		result = print_ptr_hex(addr / 16);
		if (result == -1)
			return (-1);
	}
	if (write(1, &hex[addr % 16], 1) <= 0)
		return (-1);
	return (result + 1);
}

int	print_ptr(void *p)
{
	uintptr_t	addr;
	int			result;
	int			count;

	if (!p)
		return (print_str("(nil)"));
	addr = (uintptr_t)p;
	result = print_str("0x");
	if (result == -1)
		return (-1);
	count = result;
	result = print_ptr_hex(addr);
	if (result == -1)
		return (-1);
	count += result;
	return (count);
}
