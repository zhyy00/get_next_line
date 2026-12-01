#include "get_next_line.h"
#include <stdlib.h>

t_chunk	*newchunk(char *s, int len)
{
	t_chunk	*c;

	if (len <= 0)
		return (NULL);
	c = malloc(sizeof(t_chunk));
	if (c == NULL)
		return (NULL);
	c->data = malloc(len * sizeof(char));
	if (c-> data == NULL)
		return (free(c), c = NULL, NULL);
	move(s, c->data, len);
	c->len = len;
	c->next = NULL;
	return (c);
}

void	append(t_chunk **head, t_chunk *chunk)
{
	t_chunk	*last;

	if (chunk == NULL)
		return ;
	if ((*head) == NULL)
		*head = chunk;
	else
	{
		last = *head;
		while (last->next)
			last = last->next;
		last->next = chunk;
	}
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

int	findnl(t_chunk *chunk)
{
	int	pos;

	if (chunk == NULL)
		return (-1);
	pos = 0;
	while (pos < chunk->len)
	{
		if (chunk->data[pos] == '\n')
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
