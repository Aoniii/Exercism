#include <stdlib.h>
#include <string.h>
#include "series.h"

static void free_substrings(char **substrings, size_t count) {
	for (size_t i = 0; i < count; i++)
		free(substrings[i]);
	free(substrings);
}

slices_t slices(char *input_text, unsigned int substring_length) {
	slices_t	s = { 0, NULL };
	size_t		len = strlen(input_text);

	if (substring_length == 0 || substring_length > len)
		return (s);

	size_t	count = len - substring_length + 1;
	char	**substrings = malloc(sizeof(*substrings) * count);
	if (!substrings)
		return (s);

	for (size_t i = 0; i < count; i++) {
		substrings[i] = malloc(substring_length + 1);
		if (!substrings[i]) {
			free_substrings(substrings, i);
			return (s);
		}
		memcpy(substrings[i], input_text + i, substring_length);
		substrings[i][substring_length] = '\0';
	}

	s.substring_count = count;
	s.substring = substrings;
	return (s);
}
