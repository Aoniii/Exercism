#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "crypto_square.h"

static void square(size_t len, size_t *c, size_t *r) {
	while (*c * *r < len) {
		if (*c == *r) (*c)++;
		else (*r)++;
	}
}

static char *normalize(const char *input, size_t *len) {
	char *str = malloc(strlen(input) + 1);
	if (!str)
		return (NULL);

	*len = 0;
	for (size_t i = 0; input[i]; i++)
		if (isalnum(input[i]))
			str[(*len)++] = tolower(input[i]);
	str[*len] = '\0';
	return (str);
}

char *ciphertext(const char *input) {
	if (!input)
		return (NULL);

	size_t	len;
	char	*str = normalize(input, &len);
	if (!str || len <= 1)
		return (str);

	size_t	c = 0;
	size_t	r = 0;
	square(len, &c, &r);

	char *out = malloc(c * r + (c - 1) + 1);
	if (!out) {
		free(str);
		return (NULL);
	}

	size_t pos = 0;
	for (size_t col = 0; col < c; col++) {
		if (col > 0)
			out[pos++] = ' ';
		for (size_t row = 0; row < r; row++) {
			size_t idx = row * c + col;
			out[pos++] = idx < len ? str[idx] : ' ';
		}
	}
	out[pos] = '\0';

	free(str);
	return (out);
}
