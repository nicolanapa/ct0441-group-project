#ifndef MATCH_DATA_H
#define MATCH_DATA_H
struct location {
	unsigned int status : 2; // 2^2 values = 4 possible values by using bit fields
	char type[11];
};

struct location map[9][9];
#endif