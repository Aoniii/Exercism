#include <stdbool.h>
#include <stdlib.h>
#include "pythagorean_triplet.h"

static bool find_triplet(uint16_t sum, uint16_t a, triplet_t *out) {
	uint64_t	n = sum;
	uint64_t	numerator = n * (n - 2 * a);
	uint64_t	denominator = 2 * (n - a);

	if (numerator % denominator)
		return (false);

	uint64_t b = numerator / denominator;
	if (a >= b)
		return (false);

	out->a = a;
	out->b = (uint16_t)b;
	out->c = (uint16_t)(n - a - b);
	return (true);
}

triplets_t *triplets_with_sum(uint16_t sum) {
	triplet_t	t;
	size_t		count = 0;

	for (uint16_t a = 1; 3 * a < sum; a++)
		if (find_triplet(sum, a, &t))
			count++;

	triplets_t *result = malloc(sizeof(*result) + count * sizeof(triplet_t));
	if (!result)
		return (NULL);
	result->count = count;

	size_t i = 0;
	for (uint16_t a = 1; 3 * a < sum; a++)
		if (find_triplet(sum, a, &t))
			result->triplets[i++] = t;

	return (result);
}

void free_triplets(triplets_t *triplets) {
	free(triplets);
}
