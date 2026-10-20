/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 10:47:36 by arendo            #+#    #+#             */
/*   Updated: 2026/10/20 17:58:05 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>
# include <stddef.h>
# include <stdint.h>
# include <limits.h>

int		ft_printf(const char *format, ...);
int		print_char(int c);
int		print_str(const char *str);
int		print_ptr(void *p);
int		print_signed(int n);
int		print_unsigned(unsigned int nbr);
int		print_hex(unsigned int n, char c);
size_t	ft_strlen(const char *s);

#endif
