#include <string.h>
#include "../../match_data.h"

char get_tile_character(location* tile) {
	if (tile->status == 0) {
		return '?';
	}

	if (strcmp(tile->type, "beach") == 0) {
		return tile->status == 1 ? 'b' : 'B';
	} else if (strcmp(tile->type, "forest") == 0) {
		return tile->status == 1 ? 'f' : 'F';
	} else if (strcmp(tile->type, "swamp") == 0) {
		return tile->status == 1 ? 'p' : 'P';
	} else if (strcmp(tile->type, "hill") == 0) {
		return tile->status == 1 ? 'c' : 'C';
	} else if (strcmp(tile->type, "spring") == 0) {
		return tile->status == 1 ? 'o' : 'O';
	} else if (strcmp(tile->type, "trail") == 0) {
		return tile->status == 1 ? '-' : '=';
	} else if (strcmp(tile->type, "camp") == 0) {
		return '@';
	} else if (strcmp(tile->type, "shipwreck") == 0) {
		return tile->status == 1 ? 'r' : 'R';
	} else if (strcmp(tile->type, "lighthouse") == 0) {
		return tile->status == 1 ? 'l' : 'L';
	} else if (strcmp(tile->type, "coral_cave") == 0) {
		return tile->status == 1 ? 'g' : 'G';
	} else if (strcmp(tile->type, "jaguar_den") == 0) {
		return tile->status == 1 ? 't' : 'T';
	}

	return '#';
}