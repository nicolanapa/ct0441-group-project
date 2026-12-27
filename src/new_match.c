#include <stdio.h>
#include "map_gen.h"

// By including "match_data.h", "map" can be used freely in new_match.c
// #include "match_data.h"

int new_match(/* parameters for cheat options*/) {
	map_gen();

	return 0;
}