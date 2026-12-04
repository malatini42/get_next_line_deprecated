/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/03 15:33:42 by malatini          #+#    #+#             */
/*   Updated: 2023/10/03 16:35:56 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/get_next_line_bonus.h"

int	ft_hasnewline(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*ft_newline(char *s)
{
	char	*new_line;
	int		i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	new_line = (char *)malloc(sizeof(char) * (i + 1));
	if (!new_line)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		new_line[i] = s[i];
		i++;
	}
	new_line[i] = '\0';
	return (new_line);
}

char	*ft_prep_s(char *s)
{
	int		i;
	int		j;
	char	*clean_s;

	if (!s)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i] != '\n' && s[i])
		i++;
	if (!s[i])
	{
		free(s);
		return (NULL);
	}
	clean_s = malloc(sizeof(char) * (ft_strlen(s) - i + 1));
	if (!clean_s)
		return (NULL);
	i++;
	while (s[i])
		clean_s[j++] = s[i++];
	clean_s[j] = '\0';
	free(s);
	return (clean_s);
}

static int	ft_extract_line(char **stash, char **line, int bytes_read)
{
	*line = ft_newline(*stash);
	*stash = ft_prep_s(*stash);
	if (!*line)
		return (DONE);
	if (bytes_read == 0 && !(*line)[0])
	{
		free(*line);
		*line = NULL;
		return (DONE);
	}
	return (SUCCESS);
}

int	get_next_line(int fd, char **line)
{
	static char	*s[10240];
	int			bytes_read;

	if (fd < 0 || BUFFER_SIZE < 1 || fd > 10240 || !line)
		return (ERROR);
	*line = NULL;
	bytes_read = ft_read_buffer(fd, &s[fd]);
	if (bytes_read == ERROR)
		return (ERROR);
	return (ft_extract_line(&s[fd], line, bytes_read));
}
