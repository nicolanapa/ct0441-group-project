#include <stdio.h>
#include <stdbool.h>

bool game_over_checker(unsigned int day, unsigned int n_castaway,
					   int castaway_healths[]) {
	if (day == 31) {
		printf("\n\nLa stagione degli uragani è arrivata, GAME OVER\n");

		return 1; // 1 for Game Over
	}

	for (int i = 0; i < n_castaway; ++i) {
		if (castaway_healths[i] > 0) {
			return 0;
		}
	}

	printf("Nessun naufrago è sopravvissuto, GAME OVER\n");

	return 1;
}