/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/02/25 09:18:44 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 16:36:11 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <errno.h>
# include <stdint.h>

# define ERROR -1
# define SUCCESS 1
# define DONE 0
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

typedef struct s_reader
{
	int				fd;
	char			*data;
	size_t			begin;
	size_t			end;
	size_t			capacity;
	struct s_reader	*next;
}	t_reader;

int		get_next_line(int fd, char **line);
void	gnl_clear(int fd);
int		gnl_read(int fd, char **line, t_reader **head);
void	gnl_release(int fd, t_reader **head);

#endif
