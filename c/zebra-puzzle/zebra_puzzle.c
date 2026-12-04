#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "zebra_puzzle.h"

#define PERM_COUNT	120     // 5!

static int		perms[PERM_COUNT][HOUSE_COUNT];
static size_t	perm_count = 0;

static void generate(int current[HOUSE_COUNT], bool used[HOUSE_COUNT],
	int index) {
	if (index == HOUSE_COUNT) {
		for (int i = 0; i < HOUSE_COUNT; i++)
			perms[perm_count][i] = current[i];
		perm_count++;
		return;
	}

	for (int value = 0; value < HOUSE_COUNT; value++) {
		if (used[value])
			continue;
		used[value] = true;
		current[index] = value;
		generate(current, used, index + 1);
		used[value] = false;
	}
}

static void generate_permutations(void) {
	int		current[HOUSE_COUNT];
	bool	used[HOUSE_COUNT] = { false };

	perm_count = 0;
	generate(current, used, 0);
}

static const char *nationality_names[HOUSE_COUNT] = {
	"Englishman", "Spaniard", "Ukrainian", "Norwegian", "Japanese"
};

static bool next_to(int a, int b) {
	return (abs(a - b) == 1);
}

static const char *who_lives_at(const int *nat, int position) {
	for (int n = 0; n < HOUSE_COUNT; n++)
		if (nat[n] == position)
			return (nationality_names[n]);
	return (NULL);
}

solution_t solve_puzzle(void) {
	solution_t solution = { 0 };

	generate_permutations();

	// Colors
	for (size_t a = 0; a < perm_count; a++) {
		const int *color = perms[a];

		// 6. The green house is immediately to the right of the ivory house.
		if (color[GREEN] != color[IVORY] + 1)
			continue;

		// Nationalities
		for (size_t b = 0; b < perm_count; b++) {
			const int *nat = perms[b];

			// 10. The Norwegian lives in the first house.
			if (nat[NORWEGIAN] != 0)
				continue;

			// 2. The Englishman lives in the red house.
			if (nat[ENGLISH] != color[RED])
				continue;

			// 15. The Norwegian lives next to the blue house.
			if (!next_to(nat[NORWEGIAN], color[BLUE]))
				continue;

			// Drinks
			for (size_t c = 0; c < perm_count; c++) {
				const int *drink = perms[c];

				// 9. The person in the middle house drinks milk.
				if (drink[MILK] != 2)
					continue;

				// 4. The person in the green house drinks coffee.
				if (drink[COFFEE] != color[GREEN])
					continue;

				// 5. The Ukrainian drinks tea.
				if (drink[TEA] != nat[UKRAINIAN])
					continue;

				// Hobbies
				for (size_t d = 0; d < perm_count; d++) {
					const int *hobby = perms[d];

					// 8. The person in the yellow house is a painter.
					if (hobby[PAINTING] != color[YELLOW])
						continue;

					// 13. The person who plays football drinks orange juice.
					if (hobby[FOOTBALL] != drink[ORANGE_JUICE])
						continue;

					// 14. The Japanese person plays chess.
					if (hobby[CHESS] != nat[JAPANESE])
						continue;

					// Animals
					for (size_t e = 0; e < perm_count; e++) {
						const int *animal = perms[e];

						// 3. The Spaniard owns the dog.
						if (animal[DOG] != nat[SPANISH])
							continue;

						// 7. The snail owner likes to go dancing.
						if (animal[SNAIL] != hobby[DANCING])
							continue;

						// 11. The person who enjoys reading lives in the house
						// next to the person with the fox.
						if (!next_to(hobby[READING], animal[FOX]))
							continue;

						// 12. The painter's house is next to the house with the
						// horse.
						if (!next_to(hobby[PAINTING], animal[HORSE]))
							continue;

						solution.drinks_water = who_lives_at(nat, drink[WATER]);
						solution.owns_zebra = who_lives_at(nat, animal[ZEBRA]);
						return (solution);
					}
				}
			}
		}
	}

	return (solution);
}
