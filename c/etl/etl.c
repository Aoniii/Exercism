#include <stdlib.h>
#include "etl.h"

int convert(const legacy_map *input, const size_t input_len, new_map **output) {
	new_map *out = NULL;
	int		size = 0;
	for (char c = 'A'; c <= 'Z'; c++) {
		for (uint8_t i = 0; i < input_len; i++) {
			for (uint8_t j = 0; input[i].keys[j]; j++) {
				if (input[i].keys[j] == c) {
					out = realloc(out, sizeof(new_map) * (size + 1));
					if (!out) {
						free(out);
						return (0);
					}

					out[size].key = c | 0x20;
					out[size].value = input[i].value;
					size++;
				}
			}
		}
	}

	*output = out;
	return (size);
}
