// TODO: write header

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 41
# endif

typedef struct s_chunk
{
	char			*data;
	int				len;
	struct s_chunk	*next;
}	t_chunk;

char	*get_next_line(int fd);

void	readfrom(int fd, t_chunk **stash);
char	*extractnl(t_chunk *stash);
char	*fillnl(t_chunk *cur, char *line, int posnl);
void	trimstash(t_chunk **stash);

t_chunk	*newchunk(char *s, int len);
void	append(t_chunk **head, t_chunk *chunk);
void	freestash(t_chunk **stash);
int		findnl(t_chunk *chunk);
void	move(char *from, char *to, int len);

#endif