#include <stdio.h>
#include <string.h>
#include "match_data.h"
#include "helper/rand_range.h"

extern struct location map[9][9];

int map_gen() {
	// TODO: Set beaches, camp and other random locations

		for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			if (i2 == 0 || i == 0 || i == 8 || i2 == 8) {
				map[i][i2].status = 0;
				strcpy(map[i][i2].type, "beach");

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
						break;

					case 6:
						strcpy(map[i][i2].type, "trail");
						break;
				}

				map[i][i2].status = 0;
			}
		}
	}

	// TODO: Check if there's at least one spring
	// TODO: Replace the needed tiles for the special locations

	printf("\n");

	for (int i = 0; i < 9; i++) {
		for (int i2 = 0; i2 < 9; i2++) {
			printf("%d %s   ", (int)map[i][i2].status, map[i][i2].type);
		}

		printf("\n");
	}

	return 0;
}