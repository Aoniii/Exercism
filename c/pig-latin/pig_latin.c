#define _POSIX_C_SOURCE	200809L
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>
#include "pig_latin.h"

static const char *map[7] = {
	"a", "e", "i", "o", "u", "xr", "yt",
};

static bool is_vowel(char c) {
	return (strchr("aeiou", tolower((unsigned char)c)) != NULL);
}

static bool append_word(char **str, const char *word, move_fn move,
	bool add_ay) {
	size_t		moved_len = move(word);
	const char	*moved = word;
	const char	*start = word + moved_len;
	const char	*suffix = add_ay ? "ay" : "";

	size_t	len = strlen(*str);
	size_t	start_len = strlen(start);
	size_t	suffix_len = strlen(suffix);
	size_t	space = len > 0;
	char	*tmp = realloc(*str,
		len + space + start_len + moved_len + suffix_len + 1);
	if (!tmp)
		return (false);
	*str = tmp;

	char *end = *str + len;
	if (space)
		*end++ = ' ';
	memcpy(end, start, start_len);
	end += start_len;
	memcpy(end, moved, moved_len);
	end += moved_len;
	memcpy(end, suffix, suffix_len + 1);
	return (true);
}

static size_t move_nothing(const char *word) {
	(void)word;
	return (0);
}

static size_t move_consonants(const char *word) {
	size_t n = 0;
	while (word[n] && !is_vowel(word[n]))
		n++;
	return (n);
}

static size_t move_consonants_qu(const char *word) {
	return (move_consonants(word) + 1);
}

static size_t move_consonants_y(const char *word) {
	size_t n = 0;
	while (word[n] && !is_vowel(word[n]) &&
		!(n > 0 && tolower((unsigned char)word[n]) == 'y'))
		n++;
	return (n);
}

static bool is_rule_1(const char *word) {
	for (size_t i = 0; i < sizeof(map) / sizeof(*map); i++)
		if (strncasecmp(word, map[i], strlen(map[i])) == 0)
			return (true);
	return (false);
}

static bool is_rule_2(const char *word) {
	return (isalpha((unsigned char)word[0]) && !is_vowel(word[0]));
}

static bool is_rule_3(const char *word) {
	size_t n = move_consonants(word);
	return (n > 0 && tolower((unsigned char)word[n - 1]) == 'q' &&
		   tolower((unsigned char)word[n]) == 'u');
}

static bool is_rule_4(const char *word) {
	size_t n = move_consonants_y(word);
	return (n > 0 && tolower((unsigned char)word[n]) == 'y');
}

char *translate(const char *phrase) {
	char	**ptr = split(phrase, " ");
	char	*str = calloc(1, sizeof(*str));
	if (!str)
		return (NULL);

	for (size_t i = 0; ptr[i]; i++) {
		if (is_rule_1(ptr[i]))
			append_word(&str, ptr[i], move_nothing, true);
		else if (is_rule_3(ptr[i]))
			append_word(&str, ptr[i], move_consonants_qu, true);
		else if (is_rule_4(ptr[i]))
			append_word(&str, ptr[i], move_consonants_y, true);
		else if (is_rule_2(ptr[i]))
			append_word(&str, ptr[i], move_consonants, true);
		else
			append_word(&str, ptr[i], move_nothing, false);
	}

	free_split(ptr);
	return (str);
}
