#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "word_count.h"

static void trim_quotes(char *word) {
	size_t len = strlen(word);

	size_t start = 0;
	while (start < len && word[start] == '\'')
		start++;

	while (len > start && word[len - 1] == '\'')
		len--;

	memmove(word, word + start, len - start);
	word[len - start] = 0;
}

static void to_lower(char *word) {
	for (size_t i = 0; word[i]; i++)
		word[i] = (char)tolower((unsigned char)word[i]);
}

static void normalize_word(char *word) {
	trim_quotes(word);
	to_lower(word);
}

static int find_word(const word_count_word_t *words, int count,
	const char *word) {
	for (int i = 0; i < count; i++)
		if (strcmp(words[i].text, word) == 0)
			return (i);
	return (-1);
}

static int add_word(word_count_word_t *words, int *count, const char *word) {
	if (strlen(word) > MAX_WORD_LENGTH)
		return (EXCESSIVE_LENGTH_WORD);

	int index = find_word(words, *count, word);
	if (index >= 0) {
		words[index].count++;
		return (0);
	}

	if (*count >= MAX_WORDS)
		return (EXCESSIVE_NUMBER_OF_WORDS);

	strcpy(words[*count].text, word);
	words[*count].count = 1;
	(*count)++;
	return (0);
}

int count_words(const char *sentence, word_count_word_t *words) {
	if (!sentence)
		return (0);

	char **ptr = split(sentence, NON_WORD_CHARS);
	if (!ptr)
		return (0);

	int word_count = 0;
	int status = 0;
	for (size_t i = 0; ptr[i] && status == 0; i++) {
		normalize_word(ptr[i]);
		if (ptr[i][0])
			status = add_word(words, &word_count, ptr[i]);
	}

	free_split(ptr);
	return (status ? status : word_count);
}
