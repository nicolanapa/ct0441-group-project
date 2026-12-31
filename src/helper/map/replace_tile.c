#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../../match_data.h"
#include "../rand_range.h"

int replace_tile(location* place, bool special_tile, bool internal_tile,
				 unsigned char spring_number) {
	bool loop = 1;
	//(strcmp(map[row][0].type, "coral_cave") == 0) ||
	//(|| strcmp(map[row][0].type, "jaguar_den") == 0)
	int row = 0;
	int direction = 0;

	while (loop) {
		if (internal_tile) {
			row = rand_range(1, 7);
			direction = rand_range(1, 7);
		} else {
			//
		}

		printf("\n\n%d row %d direction\n\n", row, direction);

		char* type = map[row][direction].type;

		// Alias for Spring
		if (internal_tile && !special_tile) {
			if ((row == 4 && direction == 4)) {
				continue;
			}

			strcpy(map[row][direction].type, place->type);
			map[row][direction].status = place->status;

			break;
		} else {
		}
	}

	return 0;
}