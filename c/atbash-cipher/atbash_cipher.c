#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atbash_cipher.h"

static size_t count_encode(const char *input) {
	size_t size = 0;
	for (size_t i = 0; input[i]; i++) {
		if (isalnum(input[i])) {
			size++;
			if (size % 5)
				size++;
		}
	}
	return (size);
}

char *atbash_encode(const char *input) {
	size_t	size = count_encode(input);
	char	*output = malloc(sizeof(char) * (size + 1));
	if (!output)
		return (0);

	size_t i = 0;
	for (size_t j = 0; input[j] && i < size; j++) {
		if (!isspace(input[j])) {
			if (isalnum(input[j]) && (i + (i == 6 ? 0 : 1)) % 6 == 0)
				output[i++] = ' ';

			if (isalpha(input[j]))
				output[i++] = 'z' + 'a' - (input[j] | 0x20);
			else if (isdigit(input[j]))
				output[i++] = input[j];
		}
	}
	output[i] = 0;
	return (output);
}

char *atbash_decode(const char *input) {
	char *output = malloc(sizeof(char) * (strlen(input) + 1));
	if (!output)
		return (0);

	size_t i = 0;
	for (size_t j = 0; input[j]; j++) {
		if (!isspace(input[j])) {
			if (isalpha(input[j]))
				output[i++] = 'z' + 'a' - (input[j] | 0x20);
			else
				output[i++] = input[j];
		}
	}
	output[i] = 0;

	output = realloc(output, i + 1);
	if (!output)
		return (0);

	return (output);
}
