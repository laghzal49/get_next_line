
#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

/* Reuse the last chunk for unread bytes, freeing the consumed nodes. */
void	polish_list(t_list **list)
{
	t_list	*last;
	t_list	*next;
	size_t	i;
	size_t	k;

	last = find_last_node(*list);
	while (*list != last)
	{
		next = (*list)->next;
		free((*list)->str_buf);
		free(*list);
		*list = next;
	}
	i = 0;
	while (last->str_buf[i] && last->str_buf[i] != '\n')
		i++;
	k = 0;
	if (last->str_buf[i] == '\n')
		while (last->str_buf[++i])
			last->str_buf[k++] = last->str_buf[i];
	last->str_buf[k] = '\0';
	if (!k)
		dealloc(list, NULL, NULL);
}

/* Build the next line from list */
char	*get_line(t_list *list)
{
	size_t	len;
	char	*line;

	if (!list)
		return (NULL);
	len = len_to_newline(list);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	copy_str(list, line);
	return (line);
}

/* Add a new node, transferring ownership of buf only on success. */
static int	append(t_list **list, t_list **tail, char *buf)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		return (0);
	new->str_buf = buf;
	new->next = NULL;
	if (*tail)
		(*tail)->next = new;
	else
		*list = new;
	*tail = new;
	return (1);
}

/* Read until a newline or EOF; discard stale or partial state on failure. */
void	create_list(t_list **list, int fd)
{
	t_list	*tail;
	char	*buf;
	ssize_t	r;

	tail = find_last_node(*list);
	while (!found_newline(tail))
	{
		buf = malloc((size_t)BUFFER_SIZE + 1);
		if (!buf)
			break ;
		r = read(fd, buf, BUFFER_SIZE);
		if (r > 0)
		{
			buf[r] = '\0';
			if (append(list, &tail, buf))
				continue ;
		}
		free(buf);
		if (r == 0)
			return ;
		break ;
	}
	if (!found_newline(tail))
		dealloc(list, NULL, NULL);
}

/* Main get_next_line function */
char	*get_next_line(int fd)
{
	static t_list	*list;
	static int		active_fd = -1;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		dealloc(&list, NULL, NULL);
		return (NULL);
	}
	if (active_fd != fd)
		dealloc(&list, NULL, NULL);
	active_fd = fd;
	create_list(&list, fd);
	if (!list)
		return (NULL);
	line = get_line(list);
	if (!line)
	{
		dealloc(&list, NULL, NULL);
		return (NULL);
	}
	polish_list(&list);
	return (line);
}
