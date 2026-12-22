/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/02/25 10:01:26 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 16:36:17 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/get_next_line.h"

void	gnl_release(int fd, t_reader **head)
{
	t_reader	*reader;

	while (*head && (*head)->fd != fd)
		head = &(*head)->next;
	if (!*head)
		return ;
	reader = *head;
	*head = reader->next;
	free(reader->data);
	free(reader);
}

static t_reader	*lookup(int fd, t_reader **head)
{
	t_reader	*reader;

	reader = *head;
	while (reader && reader->fd != fd)
		reader = reader->next;
	if (reader)
		return (reader);
	reader = malloc(sizeof(*reader));
	if (!reader)
		return (NULL);
	*reader = (t_reader){0};
	reader->fd = fd;
	reader->next = *head;
	*head = reader;
	return (reader);
}

/* Grow geometrically and reclaim the prefix only when space runs out. */
static int	reserve(t_reader *r, size_t chunk)
{
	size_t	size;
	size_t	i;
	char	*data;

	if (r->capacity - r->end >= chunk)
		return (SUCCESS);
	size = r->capacity;
	if (size == 0)
		size = chunk;
	if (size > SIZE_MAX / 2)
		return (ERROR);
	if (r->end - r->begin > size / 2 || chunk > size / 2)
		size *= 2;
	data = malloc(size);
	if (!data)
		return (ERROR);
	i = 0;
	while (r->begin < r->end)
		data[i++] = r->data[r->begin++];
	free(r->data);
	r->data = data;
	r->capacity = size;
	r->begin = 0;
	r->end = i;
	return (SUCCESS);
}

static int	fill_line(t_reader *r, size_t *length, size_t chunk)
{
	ssize_t	n;

	*length = 0;
	while (1)
	{
		while (*length < r->end - r->begin)
		{
			if (r->data[r->begin + *length] == '\n')
				return (SUCCESS);
			(*length)++;
		}
		if (reserve(r, chunk) == ERROR)
			return (ERROR);
		n = read(r->fd, r->data + r->end, chunk);
		if (n < 0 && errno == EINTR)
			continue ;
		if (n < 0)
			return (ERROR);
		if (n == 0)
			return (DONE);
		r->end += n;
	}
}

int	gnl_read(int fd, char **line, t_reader **head)
{
	t_reader	*r;
	size_t		length;
	size_t		i;
	int			status;

	r = lookup(fd, head);
	if (!r)
		return (ERROR);
	status = fill_line(r, &length, BUFFER_SIZE);
	if (status == ERROR || (status == DONE && !length))
		return (gnl_release(fd, head), status);
	*line = malloc(length + 1);
	if (!*line)
		return (gnl_release(fd, head), ERROR);
	i = 0;
	while (i < length)
		(*line)[i++] = r->data[r->begin++];
	(*line)[i] = '\0';
	if (status == SUCCESS)
		r->begin++;
	if (r->begin == r->end)
		gnl_release(fd, head);
	return (SUCCESS);
}
