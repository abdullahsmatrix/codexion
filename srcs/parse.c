/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amamun <amamun@student.42warsaw.pl>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 21:20:43 by amamun            #+#    #+#             */
/*   Updated: 2026/12/24 22:11:44 by amamun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_uint(const char *s, int *out)
{
	int	n;
	int	digit;

	if (!s || !*s || !out)
		return (-1);
	n = 0;
	while (*s)
	{
		if (*s < '0' || *s > '9')
			return (-1);
		digit = *s - '0';
		if (n > (INT_MAX - digit) / 10)
			return (-1);
		n = n * 10 + digit;
		s++;
	}
	*out = n;
	return (0);
}

int	parse_args(int argc, char **argv, t_params *p)
{
	if (argc != 9 || !argv || !p)
		return (-1);
	if (parse_uint(argv[1], &p->no_of_coders) == -1
		|| parse_uint(argv[2], &p->time_to_burnout) == -1
		|| parse_uint(argv[3], &p->time_to_compile) == -1
		|| parse_uint(argv[4], &p->time_to_debug) == -1
		|| parse_uint(argv[5], &p->time_to_refactor) == -1
		|| parse_uint(argv[6], &p->no_of_compiles) == -1
		|| parse_uint(argv[7], &p->dongle_cooldown) == -1)
		return (-1);
	if (p->no_of_coders < 1 || p->no_of_compiles < 1)
		return (-1);
	if (strcmp(argv[8], "fifo") == 0)
		p->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		p->scheduler = EDF;
	else
		return (-1);
	return (0);
}
