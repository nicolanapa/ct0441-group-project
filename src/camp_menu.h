#ifndef CAMP_MENU_H
#define CAMP_MENU_H
int camp_menu(unsigned int day, int castaway_healths[],
			  unsigned int castaway_names[], unsigned int n_castaway,
			  unsigned int food, unsigned int water, unsigned int wood,
			  unsigned int rope, _Bool objects[], _Bool reveal_positions,
			  _Bool key_objects[], _Bool reveal_lighthouse);
#endif