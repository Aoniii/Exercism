#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "wordy.h"

static const char *ops[4] = {
	"plus", "minus", "multiplied by", "divided by"
};

static void skip_spaces(const char **s) {
	while (isspace((unsigned char)**s))
		(*s)++;
}

static bool parse_int(const char **s, int *out) {
	char *end;
	if (!isdigit((unsigned char)**s) &&
		!((**s == '-' || **s == '+') && isdigit((unsigned char)(*s)[1])))
		return (false);
	*out = (int)strtol(*s, &end, 10);
	*s = end;
	return (true);
}

static int parse_op(const char **s) {
	for (int i = 0; i < 4; i++) {
		size_t len = strlen(ops[i]);
		if (strncmp(*s, ops[i],
			len) == 0 &&
			(isspace((unsigned char)(*s)[len]) || (*s)[len] == '?')) {
			*s += len;
			return (i);
		}
	}
	return (-1);
}

bool answer(const char *question, int *result) {
	if (!question || !result || strncmp(question, "What is ", 8) != 0)
		return (false);

	const char	*s = question + 8;
	int			acc;

	skip_spaces(&s);
	if (!parse_int(&s, &acc))
		return (false);

	for (;;) {
		skip_spaces(&s);
		if (*s == '?') break;

		int op = parse_op(&s);
		if (op < 0)
			return (false);

		skip_spaces(&s);
		int n;
		if (!parse_int(&s, &n))
			return (false);

		switch (op) {
		case 0: acc += n; break;
		case 1: acc -= n; break;
		case 2: acc *= n; break;
		case 3:
			if (n == 0)
				return (false);
			acc /= n;
			break;
		}
	}

	if (s[1] != '\0')
		return (false);

	*result = acc;
	return (true);
}
