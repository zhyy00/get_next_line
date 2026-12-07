/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:20:50 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/07 18:21:02 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_chunk
{
	char			*data;
	int				len;
	int				cap;
	struct s_chunk	*next;
}	t_chunk;

char	*get_next_line(int fd);

void	readfrom(int fd, t_chunk **stash);
char	*extractnl(t_chunk *stash);
char	*fillnl(t_chunk *cur, char *line, int posnl);
void	trimstash(t_chunk **stash);

t_chunk	*newchunk(char *s, int len);
int		append(t_chunk **stash, t_chunk **tail, char *buf, int len);
void	freestash(t_chunk **stash);
int		findnl(char *s, int len);
void	move(char *from, char *to, int len);

#endif
