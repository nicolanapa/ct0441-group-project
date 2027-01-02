#include <stdio.h>
#include "map_gen.h"
#include "camp_menu.h"
#include "match_data.h"

// By including "match_data.h", "map" can be used freely in new_match.c

int new_match(bool cheats) {
	map_gen();

	CampState state = {
		.day = 1,
		.n_castaway = 4,
		.food = 8,
		.water = 8,
		.wood = 0,
		.rope = 0,
		.objects = {0, 0}, // fish net = [0], water tank = [1]
		.reveal_positions = 0, // TODO: map cells revealing
		.key_objects = {0, 0, 0}, // lamp oil = [0], lighthouse key = objects[1], lighthouse lent = [2]
		.reveal_lighthouse = 0 // TODO: Reveal lighthouse position
	};

	unsigned int generic_castaway_health = 10;

	// TODO: Move the cheats section into a subfunction
	if (cheats) {
		bool enter_cheats_selection[3] = {0};
		char base_stats_selection;
		char reveal_position_selection;
		char final_mission_selection;

		while (!enter_cheats_selection[0]) {
			printf(
				"Vuoi modificare le statistiche base (numero naufraghi, salute "
				"dei naufraghi, quantità di risorse)? [Y/N]: ");
			scanf(" %c", &base_stats_selection);
			
			switch (base_stats_selection) {
				case 'Y': 
					bool valid_castaway_count = 0;
					while (!valid_castaway_count) {
						printf("Inserisci il numero dei naufraghi (max 30): ");
						scanf(" %u", &state.n_castaway);

						if (state.n_castaway > 0 && state.n_castaway <= 30) {
							valid_castaway_count = true;
						} else {
							printf("Valore non valido, riprova.\n");
						}
					}

					printf("Inserisci la salute base dei naufraghi: ");
					scanf(" %u", &generic_castaway_health);

					printf("Inserisci la quantità base di cibo: ");
					scanf(" %u", &state.food);

					printf("Inserisci la quantità base di acqua: ");
					scanf(" %u", &state.water);

					printf("Inserisci la quantità base di legno: ");
					scanf(" %u", &state.wood);

					printf("Inserisci la quantità base di stringa: ");
					scanf(" %u", &state.rope);

					enter_cheats_selection[0] = 1;
					break;

				case 'N':
					enter_cheats_selection[0] = 1;
					break;

				default:
					break;
			}
		}

		while (!enter_cheats_selection[1]) {
			printf("Vuoi rivelare la posizione di tutte le caselle? [Y/N]: ");
			scanf(" %c", &reveal_position_selection);

			switch (reveal_position_selection) {
				case 'Y':
					state.reveal_positions = 1;
					enter_cheats_selection[1] = 1;
					break;

				case 'N':
					enter_cheats_selection[1] = 1;
					break;

				default:
					break;
			}
		}

		while (!enter_cheats_selection[2]) {
			printf("Vuoi sbloccare subito la missione finale? [Y/N]: ");
			scanf(" %c", &final_mission_selection);

			switch (final_mission_selection) {
				case 'Y':
					state.key_objects[0] = 1;
					state.key_objects[1] = 1;
					state.key_objects[2] = 1;
					state.reveal_lighthouse = 1;
					enter_cheats_selection[2] = 1;
					break;

				case 'N':
				enter_cheats_selection[2] = 1;
					break;

				default:
					break;
			}
		}
	}

	for (int i = 0; i < state.n_castaway; ++i) {
		state.castaway_healths[i] = (int)generic_castaway_health;
		state.castaway_names[i] = i + 1;
	}

	camp_menu(&state);

	return 0;
}