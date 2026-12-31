#include <stdio.h>
#include <stdbool.h>
#include "./get_tile_character.h"
#include "../../match_data.h"

int map_output(
	bool reveal_map /*, to be extended with other useful game options*/) {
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

	printf("     ");

	for (int i2 = 0; i2 < 9; i2++) {
		printf("%d  ", i2);
	}

	printf("\n");

	for (int i = 0; i < 9; i++) {
		printf("%d    ", i);

		for (int i2 = 0; i2 < 9; i2++) {
			printf("%c  ", get_tile_character(&map[i][i2]));
		}

		printf("\n");
	}

	printf(
		"\nLegenda: #   naufrago   @   Accampamento   b/B Spiaggia\n"
		"         f/F Foresta    p/P Palude         c/C Collina\n"
		"         o/O Sorgente   -/= Sentiero       r/R Relitto\n"
		"         g/G Grotta     t/T Tana           l/L Faro\n"
		"         ?   Cascosta\n\n");

	return 0;
}