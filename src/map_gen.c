#include <stdio.h>
#include <string.h>
#include "match_data.h"

extern struct location map[9][9];

int map_gen() {
    // TODO: Set beaches, camp and other random locations 

	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			map[i][i2].status = 0;
			strcpy(map[i][i2].type, "test");
		}
	}

    // TODO: Check if there's at least one spring
    // TODO: Replace the needed tiles for the special locations

	printf("\n");

	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			printf("%d %s   ", (int)map[i][i2].status,
				   map[i][i2].type);
		}

		printf("\n");
	}

	return 0;
}