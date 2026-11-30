#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "flower_field.h"

static uint8_t count_flower(const char **garden, uint8_t i, uint8_t j,
	const size_t rows) {
	uint8_t count = 0;

	static const int	dx[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
	static const int	dy[8] = {-1, 0, 1, 1, 1, 0, -1, -1};

	for (uint8_t k = 0; k < 8; k++) {
		int x = i + dx[k];
		int y = j + dy[k];
		if (x < 0 || y < 0 || x == (int)rows)
			continue;

		if (garden[x][y] == '*')
			count++;
	}

	return (count);
}

char **annotate(const char **garden, const size_t rows) {
	if (!garden)
		return (0);

	char **annotation = malloc(sizeof(char *) * (rows + 1));
	if (!annotation)
		return (0);

	uint8_t size = strlen(garden[0]);
	uint8_t i = 0;
	for (; i < rows; i++) {
		annotation[i] = malloc(sizeof(char) * (size + 1));
		if (!annotation[i]) {
			free_annotation(annotation);
			return (0);
		}

		uint8_t j = 0;
		for (; j < size; j++) {
			if (garden[i][j] == '*') {
				annotation[i][j] = '*';
			} else {
				uint8_t k = count_flower(garden, i, j, rows);
				if (k == 0)
					annotation[i][j] = ' ';
				else
					annotation[i][j] = '0' + k;
			}
		}
		annotation[i][j] = 0;
	}
	annotation[i] = 0;
	return (annotation);
}

void free_annotation(char **annotation) {
	for (uint8_t i = 0; annotation[i]; i++)
		free(annotation[i]);
	free(annotation);
}
