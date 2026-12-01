#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "word_count.h"

void free_split(char **ptr) {
	for (size_t i = 0; ptr[i]; i++)
		free(ptr[i]);
	free(ptr);
}

static bool is_delim(char ch, const char *delimiter) {
	for (size_t i = 0; delimiter[i]; i++)
		if (delimiter[i] == ch)
			return (true);
	return (false);
}

static size_t split_count_words(const char *str, const char *delimiter) {
	size_t count = 0;

	for (size_t i = 0; str[i];) {
		while (str[i] && is_delim(str[i], delimiter))
			i++;
		if (str[i])
			count++;
		while (str[i] && !is_delim(str[i], delimiter))
			i++;
	}
	return (count);
}

static bool fill_words(char **ptr, const char *str, const char *delimiter) {
	size_t index = 0;

	for (size_t i = 0; str[i];) {
		if (is_delim(str[i], delimiter)) {
			i++;
			continue;
		}
		size_t len = 0;
		while (str[i + len] && !is_delim(str[i + len], delimiter))
			len++;
		ptr[index] = malloc(len + 1);
		if (!ptr[index]) {
			free_split(ptr);
			return (false);
		}
		memcpy(ptr[index], str + i, len);
		ptr[index][len] = '\0';
		index++;
		i += len;
	}
	ptr[index] = NULL;
	return (true);
}

char **split(const char *str, const char *delimiter) {
	char **out;

	if (!str || !delimiter)
		return (NULL);
	out = malloc(sizeof(char *) * (split_count_words(str, delimiter) + 1));
	if (!out)
		return (NULL);
	if (!fill_words(out, str, delimiter))
		return (NULL);
	return (out);
}
