#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "anagram.h"

static char *strdup_lower(const char *str) {
	char *dup = malloc(strlen(str) + 1);
	if (!dup)
		return (0);

	uint8_t i = 0;
	for (; str[i]; i++)
		dup[i] = str[i] | 0x20;
	dup[i] = 0;

	return (dup);
}

static bool is_anagram(const char *subject, const char *word) {
	if (strlen(subject) != strlen(word))
		return (false);

	char *s1 = strdup_lower(subject);
	if (!s1) return (false);
	char *s2 = strdup_lower(word);
	if (!s2) {
		free(s1);
		return (false);
	}

	if (strcmp(s1, s2) == 0) {
		free(s1);
		free(s2);
		return (false);
	}

	int8_t count[256] = {0};
	for (uint8_t i = 0; s1[i] != '\0'; i++) {
		count[(unsigned char)s1[i]]++;
		count[(unsigned char)s2[i]]--;
	}

	for (int i = 0; i < 256; i++) {
		if (count[i] != 0) {
			free(s1);
			free(s2);
			return (false);
		}
	}

	free(s1);
	free(s2);
	return (true);
}

void find_anagrams(const char *subject, struct candidates *candidates) {
	if (!candidates)
		return;

	for (size_t i = 0; i < candidates->count; i++) {
		if (is_anagram(subject, candidates->candidate[i].word))
			candidates->candidate[i].is_anagram = IS_ANAGRAM;
		else
			candidates->candidate[i].is_anagram = NOT_ANAGRAM;
	}
}
