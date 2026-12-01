#include "rail_fence_cipher.h"

static size_t next_step(size_t rail, size_t rails, bool *down) {
	size_t	step_down = 2 * (rails - 1 - rail);
	size_t	step_up = 2 * rail;
	size_t	step = *down ? step_down : step_up;

	*down = !*down;
	return (step ? step : step_down + step_up);
}

static char *transpose(const char *src, size_t rails, bool encoding) {
	size_t	len = strlen(src);
	char	*out = malloc(sizeof(*out) * (len + 1));
	if (!out)
		return (NULL);
	if (rails <= 1 || rails >= len)
		return (strcpy(out, src));

	size_t i = 0;
	for (size_t rail = 0; rail < rails; rail++) {
		bool down = true;
		for (size_t pos = rail; pos < len;
			pos += next_step(rail, rails, &down)) {
			if (encoding)
				out[i++] = src[pos];
			else
				out[pos] = src[i++];
		}
	}
	out[len] = 0;
	return (out);
}

char *encode(char *text, size_t rails) {
	return (transpose(text, rails, true));
}

char *decode(char *ciphertext, size_t rails) {
	return (transpose(ciphertext, rails, false));
}
