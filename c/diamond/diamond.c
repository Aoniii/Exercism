#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "diamond.h"

char **make_diamond(const char letter) {
	uint8_t size = (letter - 'A' + 1) * 2;
	char	**diamond = malloc(sizeof(char *) * size);
	if (!diamond)
		return (0);

	uint8_t i = 0;
	for (; i < size - 1; i++) {
		diamond[i] = malloc(sizeof(char) * size);
		if (!diamond[i]) {
			free_diamond(diamond);
			return (0);
		}

		uint8_t j = 0;
		uint8_t n = (size - 1) / 2;
		for (; j < size - 1; j++) {
			if ((abs(i - n) + abs(j - n)) == (letter - 'A'))
				diamond[i][j] = letter - abs(i - n);
			else
				diamond[i][j] = ' ';
		}
		diamond[i][j] = 0;
	}
	diamond[i] = 0;
	return (diamond);
}

void free_diamond(char **diamond) {
	for (uint8_t i = 0; diamond[i]; i++)
		free(diamond[i]);
	free(diamond);
}
