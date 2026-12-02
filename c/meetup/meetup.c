#include <string.h>
#include <time.h>
#include "meetup.h"

static const char *type[] = {
	"first", "second", "third", "fourth", "last", "teenth"
};

static const char *days[] = {
	"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

static const meetup_t meetup[] = {
	{ .start = 1, .encountered = 0, .add = 1 },
	{ .start = 1, .encountered = 1, .add = 1 },
	{ .start = 1, .encountered = 2, .add = 1 },
	{ .start = 1, .encountered = 3, .add = 1 },
	{ .start = 0, .encountered = 0, .add = -1 },
	{ .start = 13, .encountered = 0, .add = 1 },
};

static int get_id(const char *id, const char *src[], int size) {
	for (int i = 0; i < size; i++)
		if (strcmp(src[i], id) == 0)
			return (i);
	return (-1);
}

int meetup_day_of_month(unsigned int year, unsigned int month, const char *week,
	const char *day_of_week) {
	int type_id = get_id(week, type, 6);
	if (type_id == -1) return (0);
	int days_id = get_id(day_of_week, days, 7);
	if (days_id == -1) return (0);
	int encountered = 0;

	struct tm date = { 0 };
	date.tm_hour = 12;
	date.tm_isdst = -1;

	for (int i = meetup[type_id].start; 1; i += meetup[type_id].add) {
		date.tm_year = year - 1900;
		date.tm_mon = month - 1 + (type_id == 4 ? 1 : 0);
		date.tm_mday = i;
		mktime(&date);
		if (date.tm_wday == days_id) {
			if (meetup[type_id].encountered == encountered)
				break;
			encountered++;
		}
	}
	return (date.tm_mday);
}
