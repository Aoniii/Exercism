#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "secret_handshake.h"

static uint8_t value[] = {
	0x1, 0x2, 0x4, 0x8
};

static char *word[] = {
	"wink", "double blink", "close your eyes", "jump"
};

const char **commands(size_t number) {
	const char **cmds = calloc(4, sizeof(char *));

	uint8_t i = 0;
	if (number & 0x10) {
		for (int8_t j = 3; j >= 0; j--)
			if (number & value[j])
				cmds[i++] = word[j];
	} else {
		for (int8_t j = 0; j < 4; j++)
			if (number & value[j])
				cmds[i++] = word[j];
	}

	return (cmds);
}
