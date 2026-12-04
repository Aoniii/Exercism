#ifndef ZEBRA_PUZZLE_H
# define ZEBRA_PUZZLE_H

# define HOUSE_COUNT	5

typedef enum {
	RED,
	GREEN,
	IVORY,
	YELLOW,
	BLUE
}	house_color_e;

typedef enum {
	ENGLISH,
	SPANISH,
	UKRAINIAN,
	NORWEGIAN,
	JAPANESE
}	house_nationality_e;

typedef enum {
	COFFEE,
	TEA,
	MILK,
	ORANGE_JUICE,
	WATER
}	house_drink_e;

typedef enum {
	DOG,
	SNAIL,
	FOX,
	HORSE,
	ZEBRA
}	house_animal_e;

typedef enum {
	DANCING,
	PAINTING,
	READING,
	FOOTBALL,
	CHESS
}	house_hobby_e;

typedef struct {
	house_color_e		color;
	house_nationality_e nationality;
	house_drink_e		drink;
	house_animal_e		animal;
	house_hobby_e		hobby;
}	house_t;

typedef struct {
	const char	*drinks_water;
	const char	*owns_zebra;
}	solution_t;

solution_t solve_puzzle(void);

#endif
