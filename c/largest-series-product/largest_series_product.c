#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "largest_series_product.h"

static int64_t product(char *str) {
	int64_t result = 0;
	char	cpy[2];

	for (size_t i = 0; str[i]; i++) {
		strncpy(cpy, &str[i], 1);
		cpy[1] = '\0';
		if (i == 0)
			result = atoi(cpy);
		else
			result *= atoi(cpy);
	}

	return (result);
}

int64_t largest_series_product(char *digits, size_t span) {
	if (!digits)
		return (-1);

	size_t len = strlen(digits);
	if (len < span)
		return (-1);

	for (size_t i = 0; digits[i]; i++)
		if (!isdigit(digits[i]))
			return (-1);

	int64_t i = 0;
	char	*str = malloc(sizeof(char) * (span + 1));
	if (!str)
		return (-1);

	strncpy(str, digits, span);
	str[span] = '\0';
	i = product(str);
	for (size_t j = 1; j <= len - span; j++) {
		strncpy(str, &digits[j], span);
		str[span] = '\0';
		if (product(str) > i)
			i = product(str);
	}

	free(str);
	return (i);
}
