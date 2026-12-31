#include <stdio.h>
#include <stdbool.h>
#include "match_data.h"
#include "helper/map/default_map_gen.h"
#include "helper/map/replace_tile.h"
#include "helper/map/map_output.h"

struct location map[9][9]; // Definition

int map_gen() {
	unsigned char spring_number = default_map_gen();

	if (!spring_number) {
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
	replace_tile(&coral_cave, 1, 1, spring_number);
	replace_tile(&jaguar_den, 1, 1, spring_number);

	map_output(true);

	return 0;
}