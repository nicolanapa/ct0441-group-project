#include <string.h>
#include "../rand_range.h"
#include "../../match_data.h"

unsigned char default_map_gen() {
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

	return spring_number;
}