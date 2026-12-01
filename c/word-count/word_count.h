#ifndef WORD_COUNT_H
# define WORD_COUNT_H

# define NON_WORD_CHARS	\
		"\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F" \
		"\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F" \
		" !\"#$%&()*+,-./:;<=>?@[\\]^_{|}~\x7F"
# define MAX_WORDS					20
# define MAX_WORD_LENGTH			50
# define EXCESSIVE_LENGTH_WORD		-1
# define EXCESSIVE_NUMBER_OF_WORDS	-2

typedef struct word_count_word {
	char	text[MAX_WORD_LENGTH + 1];
	int		count;
}	word_count_word_t;

char	**split(const char *str, const char *delimiter);
void	free_split(char **ptr);
int		count_words(const char *sentence, word_count_word_t *words);

#endif
