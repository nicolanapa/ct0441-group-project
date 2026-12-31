#include <stdbool.h>
#include "match_data.h"
#include "helper/map/default_map_gen.h"
#include "helper/map/replace_tile.h"
#include "helper/map/map_output.h"

struct location map[9][9]; // Definition

int map_gen() {
	unsigned char spring_number = default_map_gen();

	if (!spring_number) {
		replace_tile(&(location){0, "spring"}, 0, 1, 0);

		spring_number++;
	}

	map_output(true);

	replace_tile(&(location){0, "shipwreck"}, 1, 0, spring_number);
	replace_tile(&(location){0, "lighthouse"}, 1, 0, spring_number);
	replace_tile(&(location){0, "coral_cave"}, 1, 1, spring_number);
	replace_tile(&(location){0, "jaguar_den"}, 1, 1, spring_number);

	map_output(true);

	map_output(false);

	return 0;
}