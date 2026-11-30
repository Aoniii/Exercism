#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "run_length_encoding.h"

char *encode(const char *text) {
	if (!text)
		return (0);

	char *output = calloc(1, sizeof(*output));
	if (!output)
		return (0);

	size_t	len = 0;
	size_t	nb = 0;
	char	c = text[0];
	char	buffer[32];

	size_t limit = strlen(text);
	for (size_t i = 0; i <= limit; i++) {
		if (text[i] != c) {
			size_t n = 0;
			if (nb > 1)
				n = snprintf(buffer, sizeof(buffer), "%zu", nb);

			char *tmp = realloc(output, len + n + 2);
			if (!tmp) {
				free(output);
				return (0);
			}

			output = tmp;
			memcpy(output + len, buffer, n);
			len += n;
			output[len++] = c;
			output[len] = 0;

			c = text[i];
			nb = 0;
		}
		nb++;
	}

	return (output);
}

char *decode(const char *data) {
	if (!data)
		return (0);

	char *output = calloc(1, sizeof(*output));
	if (!output)
		return (0);
	size_t len = 0;

	while (*data) {
		size_t nb = 1;
		if (isdigit(*data)) {
			char *end;
			nb = (size_t)strtol(data, &end, 10);
			data = end;
			if (!*data)
				break;
		}

		char *tmp = realloc(output, len + nb + 1);
		if (!tmp) {
			free(output);
			return (0);
		}
		output = tmp;
		memset(output + len, *data, nb);
		len += nb;
		output[len] = 0;
		data++;
	}

	return (output);
}
