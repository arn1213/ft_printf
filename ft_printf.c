/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 10:47:28 by arendo            #+#    #+#             */
/*   Updated: 2026/10/20 18:04:38 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	handle_specifier(char c, va_list *args)
{
	if (c == 'c')
		return (print_char(va_arg(*args, int)));
	else if (c == 's')
		return (print_str(va_arg(*args, char *)));
	else if (c == 'p')
		return (print_ptr(va_arg(*args, void *)));
	else if (c == 'd' || c == 'i')
		return (print_signed(va_arg(*args, int)));
	else if (c == 'u')
		return (print_unsigned(va_arg(*args, unsigned int)));
	else if (c == 'x' || c == 'X')
		return (print_hex(va_arg(*args, unsigned int), c));
	else if (c == '%')
		return (print_char(c));
	else
		return (-1);
}

static int	print_conversion(const char *str, va_list *args, int total)
{
	int	result;

	if (!str[1])
		return (-1);
	result = handle_specifier(str[1], args);
	if (result == -1)
		return (-1);
	if (INT_MAX - result < total)
		return (-1);
	return (result);
}

static int	print_literal(const char *str, int total)
{
	if (INT_MAX - 1 < total)
		return (-1);
	if (print_char(*str) == -1)
		return (-1);
	return (1);
}

static int	print_format(const char *str, va_list *args)
{
	size_t	i;
	int		total;
	int		result;

	i = 0;
	total = 0;
	if (!str)
		return (-1);
	while (str[i])
	{
		if (str[i] == '%')
		{
			result = print_conversion(&str[i], args, total);
			i++;
		}
		else
			result = print_literal(&str[i], total);
		i++;
		if (result == -1)
			return (-1);
		total += result;
	}
	return (total);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		result;

	va_start(args, str);
	result = print_format(str, &args);
	va_end(args);
	if (result == -1)
		return (-1);
	return (result);
}
