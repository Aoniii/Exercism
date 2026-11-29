#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "bob.h"

static bool is_question(char *s) {
	uint8_t i = strlen(s) - 1;
	for (; i > 0; s--)
		if (!isspace(s[i]))
			break;

	if (s[i] == '?')
		return (true);
	return (false);
}

static bool is_str_upper(char *s) {
	uint8_t count = 0;
	for (uint8_t i = 0; s[i]; s++) {
		if (isalpha(s[i])) {
			count++;
			if (!isupper(s[i]))
				return (false);
		}
	}

	if (count == 0)
		return (false);
	return (true);
}

static bool is_silence(char *s) {
	for (uint8_t i = 0; s[i]; s++)
		if (!isspace(s[i]))
			return (false);
	return (true);
}

char *hey_bob(char *greeting) {
	if (!greeting || !greeting[0] || is_silence(greeting))
		return ("Fine. Be that way!");

	if (is_question(greeting)) {
		if (is_str_upper(greeting))
			return ("Calm down, I know what I'm doing!");
		return ("Sure.");
	}

	if (is_str_upper(greeting))
		return ("Whoa, chill out!");
	return ("Whatever.");
}
