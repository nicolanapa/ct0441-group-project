#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "match_data.h"
#include "helper/rand_range.h"
#include "helper/map/default_map_gen.h"
#include "helper/map/replace_tile.h"
#include "helper/map/map_output.h"

struct location map[9][9]; // Definition

int map_gen() {
	unsigned char spring_number = default_map_gen();

	if (!spring_number) {
		printf("\n%d springs", spring_number);

		location spring = {0, "spring"};

		replace_tile(&spring, 0, 1, 0);
		spring_number++;
	}

	map_output(true);

	location shipwreck = {0, "shipwreck"};
	location lighthouse = {0, "lighthouse"};
	location coral_cave = {0, "coral_cave"};
	location jaguar_den = {0, "jaguar_den"};

	replace_tile(&shipwreck, 1, 0, spring_number);
	replace_tile(&lighthouse, 1, 0, spring_number);

	//	replace_tile(&coral_cave, 1, 1, spring_number);
	//	replace_tile(&jaguar_den, 1, 1, spring_number);

	// TODO: Replace the needed tiles for the special locations

	// TODO: Move into a function / helper
	// rand_range(1, 10) or rand_range(1,50) for more randomness?
	// e.x. [1, 5] for row; [6, 10] for direction
	int row = rand_range(0, 1);
	int direction = 0;
	printf("%d row\n\n", row);

	// If row == 1: Change a beach tile in [0...8][0] (left) or [0...8][8]
	// (right)
	if (row) {
		row = rand_range(0, 8);
		printf("%d row direction \n", row);

		// Left is 0, Right is 1
		bool left_or_right = (bool)rand_range(0, 1);

		printf("%d bool \n", left_or_right);

		if (!left_or_right) {
			// TODO: while loop until everything is cleared
			// (shipwreck and then lighthouse, same thing for springs and
			// the internal special places) Check if there's already a type
			// x and if true retry once more

			if (strcmp(map[row][0].type, "beach") == 0) {
				strcpy(map[row][0].type, "shipwreck");
			}
		} else {
			strcpy(map[row][8].type, "shipwreck");
		}
	} else {
		direction = rand_range(0, 8);

		printf("%d row %d direction \n", row, direction);

		bool floor_or_roof = (bool)rand_range(0, 1);

		printf("%d bool \n", floor_or_roof);

		if (floor_or_roof == false) {
			strcpy(map[0][direction].type, "shipwreck");
		} else {
			strcpy(map[8][direction].type, "shipwreck");
		}
	}
	row = rand_range(0, 1);
	printf("%d row\n\n", row);
	if (row) {
		row = rand_range(0, 8);
		printf("%d row direction \n", row);

		// Left is 0, Right is 1
		bool left_or_right = (bool)rand_range(0, 1);

		printf("%d bool %d \n", left_or_right, !left_or_right);

		if (left_or_right == false) {
			if (strcmp(map[row][0].type, "beach") == 0) {
				strcpy(map[row][0].type, "lighthouse");
			}
		} else {
			strcpy(map[row][8].type, "lighthouse");
		}
	} else {
		direction = rand_range(0, 8);

		printf("%d row %d direction \n", row, direction);

		bool floor_or_roof = (bool)rand_range(0, 1);

		printf("%d bool \n", floor_or_roof);

		if (!floor_or_roof) {
			strcpy(map[0][direction].type, "lighthouse");
		} else {
			strcpy(map[8][direction].type, "lighthouse");
		}
	}

	map_output(true);

	return 0;
}