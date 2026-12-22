/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/02/25 09:22:55 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 16:36:21 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/get_next_line.h"

static t_reader	**readers(void)
{
	static t_reader	*head;

	return (&head);
}

int	get_next_line(int fd, char **line)
{
	if (!line)
		return (ERROR);
	*line = NULL;
	if (fd < 0 || BUFFER_SIZE < 1 || (size_t)BUFFER_SIZE > SIZE_MAX / 2)
		return (ERROR);
	return (gnl_read(fd, line, readers()));
}

void	gnl_clear(int fd)
{
	gnl_release(fd, readers());
}
