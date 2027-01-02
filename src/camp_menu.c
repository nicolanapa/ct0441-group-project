#include <stdio.h>
#include <stdbool.h>
#include "helper/rand_range.h"
#include "helper/game_over_checker.h"
#include "match_data.h"

// #include "helper/camp/lab.h"
// #include "helper/camp/night_eating.h"
// #include "helper/camp/obtain_resource.h"
// #include "helper/camp/spedition.h"
// #include "helper/camp/warehouse.h"
// #include "helper/camp/rest.h", TODO: create file

typedef enum {
	CAMP_STAY = 0,
	CAMP_NIGHT,
	CAMP_EXIT
} CampTurnResult;


int camp_menu(CampState *state) {
	if (game_over_checker(state->day, state->n_castaway, state->castaway_healths)) {
		return 1;
	}

	// Why re-do the loop every single time?
	int n_key_objects = 0;
	for (int i = 0; i < 3; ++i) {
		if (state->key_objects[i] == 1) {
			n_key_objects++;
		}
	}

	printf(
		"\n\nGiorno %d su 30 | Naufraghi vivi: %d\n"
		"Cibo %d | Acqua %d | Legna %d | Corda %d\n"
		"Oggetti chiave trovati: %d\n" // TODO: Inserire nomi anziché numero
		"Menu dell'Accampamento:\n"
		"1. Intraprendi una spedizione\n"
		"2. Raccogli risorse nelle vicinanze\n"
		"3. Riposa\n"
		"4. Magazzino e Squadra\n"
		"5. Laboratorio\n"
		"6. Esci\n"
		"Seleziona una delle opzioni del menu [1 - 6]: ",
		state->day, state->n_castaway, state->food, state->water,
		state->wood, state->rope, n_key_objects);

	unsigned char camp_menu_input;
	int choosen_castaway = 0;
	bool enter_castaway_selection = 1;
	bool enter_lab = 1;
	unsigned char lab_object_select;

	scanf(" %c", &camp_menu_input);

	// TODO!: Refactor every option in its own Function
	// A file shouldn't be 100/200/300 lines

	// TODO: "Press any key to continue..." at the end of some menu options
	
	CampTurnResult turn_result = CAMP_STAY;

	switch (camp_menu_input) {
		case '1':
			printf("Hai scelto Intraprendi Spedizione\n");
			turn_result = CAMP_NIGHT;
			break;

		case '2': // TODO: aggiungere controllo Sorgente
			printf("Hai scelto Raccogli risorse\n");
			printf(
				"\nPossibili risultati del dado: \n"
				"1: Il naufrago si ferisce: -2 salute\n"
				"2: +2 Legna\n"
				"3: +2 Cibo\n"
				"4: +2 Acqua\n"
				"5: +1 Cibo, +1 Acqua\n"
				"6: +2 Cibo, +2 Acqua\n\n");

			for (int i = 0; i < state->n_castaway; ++i) {
				if (state->castaway_healths[i] >= 3) {
					int dice_throw_resources = rand_range(1, 6);

					switch (dice_throw_resources) {
						case 1:
							state->castaway_healths[i] -= 2;

							printf("Il naufrago %u si è ferito\n",
								   state->castaway_names[i]);
							break;

						case 2:
							state->wood += 2;

							printf("Il naufrago %u ha trovato 2 Legna\n",
								   state->castaway_names[i]);
							break;

						case 3:
							state->food += 2;

							printf("Il naufrago %u ha trovato 2 Cibo\n",
								   state->castaway_names[i]);
							break;

						case 4:
							state->water += 2;

							printf("Il naufrago %u ha trovato 2 Acqua\n",
								   state->castaway_names[i]);
							break;

						case 5:
							state->food += 1;
							state->water += 1;

							printf(
								"Il naufrago %u ha trovato 1 Cibo e 1 Acqua\n",
								state->castaway_names[i]);
							break;

						case 6:
							state->food += 2;
							state->water += 2;

							printf(
								"Il naufrago %u ha trovato 2 Cibo e 2 Acqua\n",
								state->castaway_names[i]);
							break;

						default:
							printf("Risultato: %d, errore nel tiro del dado\n",
								   dice_throw_resources);
							break;
					}

					printf("\n\n");
				}
			}

		turn_result = CAMP_NIGHT;
		break;

		case '3':
			printf("Hai scelto Riposa\n");

			for (int i = 0; i < state->n_castaway; ++i) {
				state->castaway_healths[i] += 3;

				if (state->castaway_healths[i] > 10) {
					state->castaway_healths[i] = 10;
				}
			}
			turn_result = CAMP_NIGHT;
			break;

		case '4':
			printf("Hai scelto Magazzino e Squadra\n\n");

			for (int i = 0; i < state->n_castaway; ++i) {
				printf("Naufrago %d, salute: %d\n", state->castaway_names[i],
					   state->castaway_healths[i]);
			}

			printf(
				"Risorse possedute: Cibo %d | Acqua %d | Legna %d | Corda %d\n",
				state->food, state->water, state->wood, state->rope);
			printf("Oggetti posseduti: ");

			if (state->objects[0]) {
				printf("\n*Rete per pesci");
			}
			if (state->objects[1]) {
				printf("\n*Cisterna");
			}
			if (!state->objects[0] && !state->objects[1]) {
				printf("Nessuno");
			}

			printf("\n");
			printf("Oggetti chiave posseduti: ");

			if (state->key_objects[0]) {
				printf("\n*Olio per la lampada");
			}
			if (state->key_objects[1]) {
				printf("\n*Lente del faro");
			}
			if (state->key_objects[2]) {
				printf("\n*Chiave del faro");
			}
			if (!state->key_objects[0] && !state->key_objects[1] && !state->key_objects[2]) {
				printf("Nessuno");
			}

			printf("\n");
			break;

		case '5':
			printf("Hai scelto Laboratorio\n");
			printf(
				"\n"
				"      Oggetto      |                  Descrizione             "
				"    |       Costo      | Costruibile più volte?\n"
				"     Corda(1)      |            Materiale da Costruzione      "
				"    |      2 Legna     |          Si           \n"
				" Infuso di erbe(2) | Fino a +6 salute (dado) su naufrago a "
				"scelta |      2 Cibo      |          Si           \n"
				" Rete per pesci(3) |              +1 Cibo ogni Sera           "
				"    | 2 Legna, 2 Corda |          No           \n"
				"    Cisterna(4)    |              +1 Acqua ogni Sera          "
				"    | 4 Legna, 1 Corda |          No           \n"
				"\n");

			enter_lab = 1;

			while (enter_lab) {
				printf(
					"Scegli un oggetto da costruire [1 - 4], [5] per uscire: ");
				scanf(" %c", &lab_object_select);

				switch (lab_object_select) {
					case '1':
						if (state->wood >= 2) {
							state->wood -= 2;
							state->rope++;

							printf("Hai costruito 1 corda\n");
						} else
							printf("Materiali insufficenti\n");
						break;

					case '2':
						if (state->food >= 2) {
							int castaway_on_max_health_counter = 0;

							for (int i = 0; i < state->n_castaway; ++i) {
								if (state->castaway_healths[i] == 10) {
									castaway_on_max_health_counter++;
								}
							}
							if (castaway_on_max_health_counter == state->n_castaway) {
								printf(
									"Nessuno dei naufraghi ha bisogno di cure");
							} else {
								state->food -= 2;
								enter_castaway_selection = 1;

								while (enter_castaway_selection) {
									printf(
										"Scegli un naufrago che NON è a vita "
										"massima (10 HP): ");
									scanf(" %d", &choosen_castaway);

									choosen_castaway -= 1; // to use as index

									if (choosen_castaway >= state->n_castaway ||
										choosen_castaway < 0) {
										printf(
											"Il naufrago selezionato non "
											"esiste, riprovare\n");
									} else if (state->castaway_healths
												   [choosen_castaway] <= 0) {
										printf(
											"Il naufrago selezionato non "
											"esiste, riprovare\n");
									} else if (state->castaway_healths
												   [choosen_castaway] == 10) {
										printf(
											"Il naufrago è a vita massima e "
											"quindi non può essere curato, "
											"riprovare\n");
									} else {
										int dice_throw_lab = rand_range(1, 6);

										// This part is not readable
										if ((state->castaway_healths
												 [choosen_castaway] +
											 dice_throw_lab) > 10) {
											dice_throw_lab =
												dice_throw_lab -
												((state->castaway_healths
													  [choosen_castaway] +
												  dice_throw_lab) -
												 10);
										}

										state->castaway_healths[choosen_castaway] +=
											dice_throw_lab;

										printf(
											"Il naufrago si è curato di %d "
											"punti salute\n",
											dice_throw_lab);

										enter_castaway_selection = 0;
									}
								}
							}
						} else
							printf("Materiali insufficienti\n");
						break;

					case '3':
						if (!state->objects[0]) {
							if (state->wood >= 2 && state->rope >= 2) {
								state->wood -= 2;
								state->rope -= 2;
								state->objects[0] = 1;
								printf("Hai costruito la rete per pesci\n");
							} else
								printf("Materiali insufficienti\n");
						} else
							printf("La rete per pesci è stata già costruita\n");
						break;

					case '4':
						if (!state->objects[1]) {
							if (state->wood >= 4 && state->rope >= 1) {
								state->wood -= 4;
								state->rope--;
								state->objects[1] = 1;
								printf("Hai costruito la cisterna\n");
							} else
								printf("Materiali insufficenti\n");
						} else
							printf("La cisterna è stata già costruita\n");
						break;

					case '5':
						enter_lab = 0;
						break;

					default:
						break;
				}
			}
			break;

		case '6':
			char leave_option = '\0';
			while (leave_option != 'Y' && leave_option != 'N') {
				printf(
						"Stai lasciando l'isola: perderai i tuoi progressi. "
						"Sei sicuro di voler procedere? [Y/N]: ");
				if (scanf(" %c", &leave_option) != 1) {
					return -1;
				}
			}
			if (leave_option == 'Y') {
				printf("\n");
				turn_result = CAMP_EXIT;
			}
			break;
		
	}

	if (turn_result == CAMP_EXIT) {
		return 0;
	}

	if (turn_result == CAMP_NIGHT) {
		for (unsigned int i = 0; i < state->n_castaway; ++i) {
			if (state->food > 0 && state->castaway_healths[i] > 0) {
				state->food--;
				printf("Cibo consumato da naufrago %u\n", state->castaway_names[i]);
			} else if (state->castaway_healths[i] > 0) {
				state->castaway_healths[i] -= 2;
				printf("Il naufrago %u prende 2 danni per mancanza di cibo\n",
				  	 state->castaway_names[i]);
			}

			if (state->water > 0 && state->castaway_healths[i] > 0) {
				state->water--;
				printf("Acqua consumata da naufrago %u\n", state->castaway_names[i]);
			} else if (state->castaway_healths[i] > 0) {
				state->castaway_healths[i] -= 2;
				printf("Il naufrago %u prende 2 danni per mancanza di acqua\n",
				   	state->castaway_names[i]);
			}

			if (state->castaway_healths[i] <= 0) {
				printf("Il naufrago %u è morto\n", state->castaway_names[i]);

				for (unsigned int j = i; j + 1 < state->n_castaway; ++j) {
					state->castaway_healths[j] = state->castaway_healths[j + 1];
					state->castaway_names[j] = state->castaway_names[j + 1];
				}
				state->castaway_healths[state->n_castaway - 1] = 0;
				state->castaway_names[state->n_castaway - 1] = 0;

				state->n_castaway--;
				if (i > 0) {
					i--;
				} else {
					i = (unsigned int)-1;
				}
			}
		}

		if (state->objects[0]) {
			state->food++;
			printf("Grazie alla rete da pesca, hai ottenuto +1 cibo\n");
		}
		if (state->objects[1]) {
			state->water++;
			printf("Grazie alla cisterna, hai ottenuto +1 acqua\n");
		}

		state->day++;
	}

	return camp_menu(state);
}