/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 22:27:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/04 23:50:38 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <stdlib.h>
#include "X11/X.h"
#include "X11/keysym.h"
#include <fcntl.h>

int	check_split(t_data *data, char *str)
{
	int	c;

	c = 0;
	while (*str)
	{
		// can do a conditional checks for split string here
		c++;
		str++;
	}
	if (!data->draw.x)
		data->draw.x = c;
	else if (data->draw.x != c)
		return (0);
	return (1);
}

int	check_rnc(t_data *data, char *line)
{
	char **temp;
	char *ptr;
	int	r;

	r = 0;
	temp = ft_split(line, ' ');
	ptr = *temp;
	while (ptr)
	{
		if (!check_split(data, ptr))
			return (ERR_COL);
		ptr++;
		r++;
	}
	if (!data->draw.y)
		data->draw.y = r;
	else if (data->draw.y != r)
		return (0);
	return (1);
}

int	map_check(t_data *data, char *av)
{
	int fd;
	char *line;

	fd = open(av, O_RDONLY);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (!check_rnc(data, line));
			return (0);
	}
}

int main(int ac, char *av[])
{
	t_data data;

	if (ac != 2)
	{
		ft_printf("Error! Arguments: \"./fdf maps/test_maps/42.fdf\"\n");
	}
	map_check(&data, av[1]);
	ft_memset(&data, 0, sizeof(t_data));

	return EXIT_SUCCESS;
}
