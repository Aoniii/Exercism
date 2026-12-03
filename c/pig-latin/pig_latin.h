#ifndef PIG_LATIN_H
# define PIG_LATIN_H

# include <stdlib.h>

typedef size_t (*move_fn)(const char *word);

char *translate(const char *phrase);

char	**split(const char *str, const char *delimiter);
void	free_split(char **ptr);

#endif
