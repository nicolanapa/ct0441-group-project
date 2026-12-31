#include <stdio.h>
#include <stdbool.h>
#include "../../match_data.h"

int map_output(bool reveal_map) {
	printf("\n");

	if (reveal_map) {
		for (int i = 0; i < 9; i++) {
			for (int i2 = 0; i2 < 9; i2++) {
				printf("%u %s   ", map[i][i2].status, map[i][i2].type);
			}

			printf("\n");
		}

		return 0;
	}

	printf("\n");

	return 0;
}