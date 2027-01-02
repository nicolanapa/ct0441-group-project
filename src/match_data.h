#ifndef MATCH_DATA_H
#define MATCH_DATA_H
#include <stdbool.h>
struct location {
	unsigned int status
		: 2; // 2^2 values = 4 possible values by using bit fields
	char type[11];
};

typedef struct location location;

typedef struct {
	unsigned int day;
	int castaway_healths[30];
	unsigned int castaway_names[30];
	unsigned int n_castaway;
	unsigned int food;
	unsigned int water;
	unsigned int wood;
	unsigned int rope;
	bool objects[2];        // fish net = [0], water tank = [1]
	bool reveal_positions;
	bool key_objects[3];    // lamp oil = [0], lighthouse key = objects[1], lighthouse lent = [2]
	bool reveal_lighthouse;
} CampState;

extern struct location map[9][9]; // Declaration
#endif

