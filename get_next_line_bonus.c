/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:20:33 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/07 19:14:13 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>
#include <unistd.h>

void	readfrom(int fd, t_chunk **stash)
{
	t_chunk	*tail;
	char	*buf;
	ssize_t	cntread;

	buf = malloc((size_t)BUFFER_SIZE * sizeof(char));
	if (buf == NULL)
		return (freestash(stash));
	tail = *stash;
	while (tail && tail->next)
		tail = tail->next;
	cntread = 1;
	while (cntread > 0)
	{
		cntread = read(fd, buf, BUFFER_SIZE);
		if (cntread <= 0)
			break ;
		if (!append(stash, &tail, buf, cntread))
			return (free(buf), freestash(stash));
		if (findnl(buf, cntread) != -1)
			break ;
	}
	free(buf);
	if (cntread < 0)
		freestash(stash);
}

char	*extractnl(t_chunk *stash)
{
	char	*line;
	t_chunk	*cur;
	int		len;
	int		posnl;

	if (stash == NULL)
		return (NULL);
	len = 0;
	cur = stash;
	while (cur->next && findnl(cur->data, cur->len) == -1)
	{
		len += cur->len;
		cur = cur->next;
	}
	posnl = findnl(cur->data, cur->len);
	if (posnl == -1)
		len += cur->len;
	else
		len += posnl + 1;
	line = malloc((len + 1) * sizeof(char));
	if (line == NULL)
		return (NULL);
	line[len] = '\0';
	return (fillnl(stash, line, posnl));
}

char	*fillnl(t_chunk *cur, char *line, int posnl)
{
	int	offset;

	offset = 0;
	while (cur->next && findnl(cur->data, cur->len) == -1)
	{
		move(cur->data, line + offset, cur->len);
		offset += cur->len;
		cur = cur->next;
	}
	if (posnl == -1)
		move(cur->data, line + offset, cur->len);
	else
		move(cur->data, line + offset, posnl + 1);
	return (line);
}

void	trimstash(t_chunk **stash)
{
	t_chunk	*cur;
	t_chunk	*next;
	int		posnl;
	int		rest;

	if (stash == NULL || (*stash) == NULL)
		return ;
	cur = *stash;
	while (cur->next && findnl(cur->data, cur->len) == -1)
	{
		next = cur->next;
		free(cur->data);
		free(cur);
		cur = next;
	}
	posnl = findnl(cur->data, cur->len);
	if (posnl == -1 || posnl + 1 == cur->len)
		return (*stash = cur->next, free(cur->data), free(cur));
	rest = cur->len - (posnl + 1);
	move(cur->data + posnl + 1, cur->data, rest);
	cur->len = rest;
	*stash = cur;
}

char	*get_next_line(int fd)
{
	static t_chunk	*stash[1024];
	char			*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (freestash(&stash[fd]), NULL);
	if (!stash[fd] || findnl(stash[fd]->data, stash[fd]->len) == -1)
		readfrom(fd, &stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extractnl(stash[fd]);
	if (!line)
		return (freestash(&stash[fd]), NULL);
	trimstash(&stash[fd]);
	return (line);
}
