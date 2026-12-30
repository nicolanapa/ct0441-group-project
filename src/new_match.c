#include <stdio.h>
#include <stdbool.h>
#include "map_gen.h"
#include "camp_menu.h"

// By including "match_data.h", "map" can be used freely in new_match.c
// #include "match_data.h"

int new_match(bool cheats) {
	map_gen();

	// TODO?: Struct for all these variables
	// to allow Bit Fields usage (to reduce memory used)
	// and easier passing in Function Parameters
	unsigned int day = 1;
	int castaway_healths[30];
	unsigned int castaway_names[30];
	unsigned int n_castaway = 4;
	unsigned int food = 8;
	unsigned int water = 8;
	unsigned int wood = 0;
	unsigned int rope = 0;

	bool objects[2] = {0};		// fish net = [0], water tank = [1]
	bool reveal_positions = 0;	// TODO: map cells revealing
	bool key_objects[3] = {0};	// lamp oil = [0], lighthouse key = objects[1],
								// lighthouse lent = [2]
	bool reveal_lighthouse = 0; // TODO: Reveal lighthouse position

	unsigned int generic_castaway_health = 10;

	// TODO: Move the cheats section into a subfunction
	if (cheats) {
		bool enter_cheats_selection[3] = {0};
		char base_stats_selection;
		char reveal_position_selection;
		char final_mission_selection;
		bool cheat_selection_error = 1;

		while (!enter_cheats_selection[0]) {
			printf(
				"Vuoi modificare le statistiche base (numero naufraghi, salute "
				"dei naufraghi, quantità di risorse)? [Y/N]: ");
			scanf(" %c", &base_stats_selection);

			switch (base_stats_selection) {
				case 'Y':
					while (cheat_selection_error) {
						printf("Inserisci il numero dei naufraghi (max 30): ");
						scanf(" %u", &n_castaway);

						if (n_castaway > 0 && n_castaway < 31) {
							enter_cheats_selection[0] = 0;
						}
					}

					printf("Inserisci la salute base dei naufraghi: ");
					scanf(" %u", &generic_castaway_health);

					printf("Inserisci la quantità base di cibo: ");
					scanf(" %u", &food);

					printf("Inserisci la quantità base di acqua: ");
					scanf(" %u", &water);

					printf("Inserisci la quantità base di legno: ");
					scanf(" %u", &wood);

					printf("Inserisci la quantità base di stringa: ");
					scanf(" %u", &rope);

					break;

				case 'N':
					break;

				default:
					enter_cheats_selection[0] = 1;
					break;
			}
		}

		while (!enter_cheats_selection[1]) {
			printf("Vuoi rivelare la posizione di tutte le caselle? [Y/N]: ");
			scanf(" %c", &reveal_position_selection);

			switch (reveal_position_selection) {
				case 'Y':
					reveal_positions = 1;

				case 'N':
					break;

				default:
					enter_cheats_selection[1] = 1;
					break;
			}
		}

		while (!enter_cheats_selection[2]) {
			printf("Vuoi sbloccare subito la missione finale? [Y/N]: ");
			scanf(" %c", &final_mission_selection);

			switch (final_mission_selection) {
				case 'Y':
					key_objects[0] = 1;
					key_objects[1] = 1;
					key_objects[2] = 1;
					reveal_lighthouse = 1;

				case 'N':
					break;

				default:
					enter_cheats_selection[2] = 1;
					break;
			}
		}
	}

	for (int i = 0; i < n_castaway; ++i) {
		castaway_healths[i] = generic_castaway_health;
		castaway_names[i] = i + 1;
	}

	camp_menu(day, castaway_healths, castaway_names, n_castaway, food, water,
			  wood, rope, objects, reveal_positions, key_objects,
			  reveal_lighthouse);

	return 0;
}