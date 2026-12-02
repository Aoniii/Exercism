#ifndef MEETUP_H
# define MEETUP_H

typedef struct {
	int start;
	int encountered;
	int add;
}	meetup_t;

int meetup_day_of_month(unsigned int year, unsigned int month, const char *week,
	const char *day_of_week);

#endif
