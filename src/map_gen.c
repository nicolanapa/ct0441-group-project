#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "match_data.h"
#include "helper/rand_range.h"

struct location map[9][9]; // Definition

int map_gen() {
	unsigned char spring_number = 0;

	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			if (i2 == 0 || i == 0 || i == 8 || i2 == 8) {
				map[i][i2].status = 0;
				strcpy(map[i][i2].type, "beach");

			} else if (i == 4 && i2 == 4) {
				map[i][i2].status = 2;
				strcpy(map[i][i2].type, "camp");
			} else {
				int random_number = rand_range(1, 6);

				switch (random_number) {
					case 1:
					case 2:
						strcpy(map[i][i2].type, "forest");
						break;

					case 3:
						strcpy(map[i][i2].type, "swamp");
						break;

					case 4:
						strcpy(map[i][i2].type, "hill");
						break;

					case 5:
						strcpy(map[i][i2].type, "spring");

						spring_number++;
						break;

					case 6:
						strcpy(map[i][i2].type, "trail");
						break;
				}

				map[i][i2].status = 0;
			}
		}
	}

	printf("\n");

	// if (!spring_number) {
	//  TODO: Check if there's at least one spring

	printf("%d springs\n", spring_number);
	//}

	// TODO: Helper that outputs the whole map, in either game (single
	// characters) or developer view (full details)
	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			printf("%d %s   ", (int)map[i][i2].status, map[i][i2].type);
		}

		printf("\n");
	}

	// TODO: Replace the needed tiles for the special locations

	// TODO: Move into a function / helper
	// rand_range(1, 10) or rand_range(1,50) for more randomness? e.x. [1, 5]
	// for row; [6, 10] for direction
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
			// (shipwreck and then lighthouse, same thing for springs and the
			// internal special places) Check if there's already a type x and if
			// true retry once more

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

	printf("\n\n");
	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			printf("%d %s   ", (int)map[i][i2].status, map[i][i2].type);
		}

		printf("\n");
	}

	return 0;
}