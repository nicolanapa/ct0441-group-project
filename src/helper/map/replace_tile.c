#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../../match_data.h"
#include "../rand_range.h"

int replace_tile(location* place, bool special_tile, bool internal_tile,
				 unsigned char spring_number) {
	//(strcmp(map[row][0].type, "coral_cave") == 0) ||
	//(|| strcmp(map[row][0].type, "jaguar_den") == 0)
	int row = 0;
	int direction = 0;
	int row_or_direction = 0;
	bool which_side = 0;

	while (1) {
		location* choosen_place;

		if (internal_tile) {
			row = rand_range(1, 7);
			direction = rand_range(1, 7);

			choosen_place = &map[row][direction];
		} else {
			row = rand_range(0, 8);
			direction = rand_range(0, 8);

			row_or_direction = rand_range(1, 100);

			// I'm trying to make this part as general as possible!
			// if row_or_direction <= 50, then row is selected
			// if row is selected, which_side means left (0) or right (1)
			// left: map[row][0], right: map[row][8]
			// if direction is selected, which_side means floor (0) or roof
			// (1) floor: map[0][direction], roof: map[8][direction]
			which_side = (bool)rand_range(0, 1);

			if (row_or_direction <= 50) {
				if (!which_side) {
					choosen_place = &map[row][0];
				} else {
					choosen_place = &map[row][8];
				}
			} else {
				if (!which_side) {
					choosen_place = &map[0][direction];
				} else {
					choosen_place = &map[8][direction];
				}
			}
		}

		printf("\n\n%d row %d direction %d %d\n\n", row, direction,
			   row_or_direction, which_side);

		// Alias for Spring
		if (internal_tile && !special_tile) {
			if ((row == 4 && direction == 4)) {
				continue;
			}

			strcpy(choosen_place->type, place->type);
			choosen_place->status = place->status;

			break;
		} else if (internal_tile) { // Alias for Coral Cave and Jaguar Den
			continue;
		}

		// Alias for Lighthouse and Shipwreck
		if (row_or_direction <= 50) {
			if (!which_side && (strcmp(choosen_place->type, "beach") == 0)) {
				strcpy(choosen_place->type, place->type);
				choosen_place->status = place->status;

				break;

			} else if (which_side &&
					   (strcmp(choosen_place->type, "beach") == 0)) {
				strcpy(choosen_place->type, place->type);
				choosen_place->status = place->status;

				break;
			}
		} else {
			if (!which_side && (strcmp(choosen_place->type, "beach") == 0)) {
				strcpy(choosen_place->type, place->type);
				choosen_place->status = place->status;

				break;
			} else if (which_side &&
					   (strcmp(choosen_place->type, "beach") == 0)) {
				strcpy(choosen_place->type, place->type);
				choosen_place->status = place->status;

				break;
			}
		}
	}

	return 0;
}