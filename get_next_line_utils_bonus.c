/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:21:20 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/07 18:21:23 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>

t_chunk	*newchunk(char *s, int len)
{
	t_chunk	*c;
	int		cap;

	if (len <= 0)
		return (NULL);
	cap = 4096;
	if (len > cap)
		cap = len;
	c = malloc(sizeof(t_chunk));
	if (c == NULL)
		return (NULL);
	c->data = malloc(cap * sizeof(char));
	if (c->data == NULL)
		return (free(c), NULL);
	move(s, c->data, len);
	c->len = len;
	c->cap = cap;
	c->next = NULL;
	return (c);
}

int	append(t_chunk **stash, t_chunk **tail, char *buf, int len)
{
	t_chunk	*tmp;

	if (tail && *tail && ((*tail)->len + len <= (*tail)->cap))
	{
		move(buf, (*tail)->data + (*tail)->len, len);
		(*tail)->len += len;
		return (1);
	}
	tmp = newchunk(buf, len);
	if (tmp == NULL)
		return (0);
	if (!stash || !(*stash))
		(*stash) = tmp;
	else
		(*tail)->next = tmp;
	(*tail) = tmp;
	return (1);
}

void	freestash(t_chunk **stash)
{
	t_chunk	*current;
	t_chunk	*next;

	if (stash == NULL || (*stash) == NULL)
		return ;
	current = *stash;
	while (current != NULL)
	{
		next = current->next;
		free(current->data);
		free(current);
		current = next;
	}
	*stash = NULL;
}

int	findnl(char *s, int len)
{
	int	pos;

	if (s == NULL)
		return (-1);
	pos = 0;
	while (pos < len)
	{
		if (s[pos] == '\n')
			return (pos);
		pos++;
	}
	return (-1);
}

void	move(char *from, char *to, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		to[i] = from[i];
		i++;
	}
}
