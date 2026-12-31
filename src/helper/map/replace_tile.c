#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../../match_data.h"
#include "../rand_range.h"

int replace_tile(location* place, bool special_tile, bool internal_tile,
				 unsigned char spring_number) {
	int row = 0;
	int direction = 0;
	int row_or_direction = 0;
	bool which_side = 0;

	// TODO: Fast refactor of row, direction and rand_range
	// TODO: refactor of
	// strcpy(choosen_tile->type, place->type);
	// choosen_tile->status = place->status;
	while (1) {
		location* choosen_tile;

		if (internal_tile) {
			row = rand_range(1, 7);
			direction = rand_range(1, 7);

			choosen_tile = &map[row][direction];
		} else {
			row = rand_range(0, 8);
			direction = rand_range(0, 8);

			row_or_direction = rand_range(1, 100);

			// I'm trying to make this part as general as possible!
			// if row_or_direction <= 50, then row is selected

			// if row is selected, which_side means left (0) or right (1)
			// left: map[row][0], right: map[row][8]

			// if direction is selected, which_side means floor (0) or roof (1)
			// floor: map[0][direction], roof: map[8][direction]
			which_side = (bool)rand_range(0, 1);

			if (row_or_direction <= 50) {
				if (!which_side) {
					choosen_tile = &map[row][0];
				} else {
					choosen_tile = &map[row][8];
				}
			} else {
				if (!which_side) {
					choosen_tile = &map[0][direction];
				} else {
					choosen_tile = &map[8][direction];
				}
			}
		}

		printf("\n\n%d row %d direction %d %d\n\n", row, direction,
			   row_or_direction, which_side);

		if (internal_tile && row == 4 && direction == 4) {
			continue;
		}

		// Alias for Spring
		if (internal_tile && !special_tile) {
			strcpy(choosen_tile->type, place->type);
			choosen_tile->status = place->status;

			break;
		} else if (internal_tile) { // Alias for Coral Cave and Jaguar Den
			if ((strcmp(choosen_tile->type, "spring") == 0) &&
				spring_number == 1) {
				continue;
			}

			if ((strcmp(choosen_tile->type, "coral_cave") == 0) ||
				(strcmp(choosen_tile->type, "jaguar_den") == 0)) {
				continue;
			}

			strcpy(choosen_tile->type, place->type);
			choosen_tile->status = place->status;

			break;
		}

		// Alias for Lighthouse and Shipwreck

		bool is_beach_tile = strcmp(choosen_tile->type, "beach") == 0;
		if (!is_beach_tile) {
			continue;
		}

		strcpy(choosen_tile->type, place->type);
		choosen_tile->status = place->status;

		break;
	}

	return 0;
}