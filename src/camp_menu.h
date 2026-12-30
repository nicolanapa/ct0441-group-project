#ifndef CAMP_MENU_H
#define CAMP_MENU_H
int camp_menu(unsigned int day, int castaway_healths[],
			  unsigned int castaway_names[], unsigned int n_castaway,
			  unsigned int food, unsigned int water, unsigned int wood,
			  unsigned int rope, bool objects[], bool reveal_positions,
			  bool key_objects[], bool reveal_lighthouse);
#endif