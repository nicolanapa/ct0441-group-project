#include <stdio.h>
#include <stdbool.h>
#include "helper/rand_range.h"

int camp_menu(unsigned int day, int castaway_healths[],
			  unsigned int castaway_names[], unsigned int n_castaway,
			  unsigned int food, unsigned int water, unsigned int wood,
			  unsigned int rope, bool objects[], bool reveal_positions,
			  bool key_objects[], bool reveal_lighthouse) {
	// TODO: Helper Function to return if game over
	if (day == 0) {
		return 0;
	} else if (day == 31) {
		printf("\n\nLa stagione degli uragani è arrivata, ");
		printf("GAME OVER\n");

		return camp_menu(0, castaway_healths, castaway_names, n_castaway, food,
						 water, wood, rope, objects, reveal_positions,
						 key_objects, reveal_lighthouse);
	}

	int count_dead_castaways = 0;

	for (int i = 0; i < n_castaway; ++i) {
		if (castaway_healths[i] == 0) {
			count_dead_castaways++;
		}
	}

	if (count_dead_castaways == n_castaway) {
		printf("Nessun naufrago è sopravvissuto, ");
		printf("GAME OVER\n");

		return camp_menu(0, castaway_healths, castaway_names, n_castaway, food,
						 water, wood, rope, objects, reveal_positions,
						 key_objects, reveal_lighthouse);
	}

	int n_key_objects = 0;
	for (int i = 0; i < 3; ++i) {
		if (key_objects[i] == 1) {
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
		day, n_castaway, food, water, wood, rope, n_key_objects);

	unsigned char camp_menu_input;
	int choosen_castaway = 0;
	bool enter_castaway_selection = 1;
	bool enter_lab = 1;
	unsigned char lab_object_select;
	unsigned char leave_option = 'D';
	bool go_to_night = 0;

	scanf(" %c", &camp_menu_input);

	// TODO!: Refactor every option in its own Function
	// A file shouldn't be 100/200/300 lines

	// TODO: "Press any key to continue..." at the end of some menu options

	switch (camp_menu_input) {
		case '1':
			/*
			while(!case_exit){
				printf("Scegli un naufrago con almeno 3 punti salute: ");
				scanf(" %d", &choosen_castaway);
				if(choosen_castaway > n_castaway || choosen_castaway < 1){
					printf("Il naufrago selezionato non esiste, riprovare");
				} else {

					case_exit=1;
				}

			}
			*/

			printf("Hai scelto Intraprendi Spedizione\n");
			go_to_night = 1;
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

			for (int i = 0; i < n_castaway; ++i) {
				if (castaway_healths[i] >= 3) {
					int dice_throw_resources = rand_range(1, 6);

					switch (dice_throw_resources) {
						case 1:
							castaway_healths[i] -= 2;

							printf("Il naufrago %u si è ferito\n",
								   castaway_names[i]);
							break;

						case 2:
							wood += 2;

							printf("Il naufrago %u ha trovato 2 Legna\n",
								   castaway_names[i]);
							break;

						case 3:
							food += 2;

							printf("Il naufrago %u ha trovato 2 Cibo\n",
								   castaway_names[i]);
							break;

						case 4:
							water += 2;

							printf("Il naufrago %u ha trovato 2 Acqua\n",
								   castaway_names[i]);
							break;

						case 5:
							food += 1;
							water += 1;

							printf(
								"Il naufrago %u ha trovato 1 Cibo e 1 Acqua\n",
								castaway_names[i]);
							break;

						case 6:
							food += 2;
							water += 2;

							printf(
								"Il naufrago %u ha trovato 2 Cibo e 2 Acqua\n",
								castaway_names[i]);
							break;

						default:
							printf("Risultato: %d, errore nel tiro del dado\n",
								   dice_throw_resources);
							break;
					}

					printf("\n\n");
				}
			}

			go_to_night = 1;
			break;

		case '3':
			printf("Hai scelto Riposa\n");

			for (int i = 0; i < n_castaway; ++i) {
				castaway_healths[i] += 3;

				if (castaway_healths[i] > 10) {
					castaway_healths[i] = 10;
				}
			}
			go_to_night = 1;
			break;

		case '4':
			printf("Hai scelto Magazzino e Squadra\n\n");

			for (int i = 0; i < n_castaway; ++i) {
				printf("Naufrago %d, salute: %d\n", castaway_names[i],
					   castaway_healths[i]);
			}

			printf(
				"Risorse possedute: Cibo %d | Acqua %d | Legna %d | Corda %d\n",
				food, water, wood, rope);
			printf("Oggetti posseduti: ");

			if (objects[0]) {
				printf("\n*Rete per pesci");
			}
			if (objects[1]) {
				printf("\n*Cisterna");
			}
			if (!objects[0] && !objects[1]) {
				printf("Nessuno");
			}

			printf("\n");
			printf("Oggetti chiave posseduti: ");

			if (key_objects[0]) {
				printf("\n*Olio per la lampada");
			}
			if (key_objects[1]) {
				printf("\n*Lente del faro");
			}
			if (key_objects[2]) {
				printf("\n*Chiave del faro");
			}
			if (!key_objects[0] && !key_objects[1] && !key_objects[2]) {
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
						if (wood >= 2) {
							wood -= 2;
							rope++;

							printf("Hai costruito 1 corda\n");
						} else
							printf("Materiali insufficenti\n");
						break;

					case '2':
						if (food >= 2) {
							int castaway_on_max_health_counter = 0;

							for (int i = 0; i < n_castaway; ++i) {
								if (castaway_healths[i] == 10) {
									castaway_on_max_health_counter++;
								}
							}
							if (castaway_on_max_health_counter == n_castaway) {
								printf(
									"Nessuno dei naufraghi ha bisogno di cure");
							} else {
								food -= 2;
								enter_castaway_selection = 1;

								while (enter_castaway_selection) {
									printf(
										"Scegli un naufrago che NON è a vita "
										"massima (10 HP): ");
									scanf(" %d", &choosen_castaway);

									choosen_castaway -= 1; // to use as index

									if (choosen_castaway >= n_castaway ||
										choosen_castaway < 0) {
										printf(
											"Il naufrago selezionato non "
											"esiste, riprovare\n");
									} else if (castaway_healths
												   [choosen_castaway] <= 0) {
										printf(
											"Il naufrago selezionato non "
											"esiste, riprovare\n");
									} else if (castaway_healths
												   [choosen_castaway] == 10) {
										printf(
											"Il naufrago è a vita massima e "
											"quindi non può essere curato, "
											"riprovare\n");
									} else {
										int dice_throw_lab = rand_range(1, 6);

										// This part is not readable
										if ((castaway_healths
												 [choosen_castaway] +
											 dice_throw_lab) > 10) {
											dice_throw_lab =
												dice_throw_lab -
												((castaway_healths
													  [choosen_castaway] +
												  dice_throw_lab) -
												 10);
										}

										castaway_healths[choosen_castaway] +=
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
						if (!objects[0]) {
							if (wood >= 2 && rope >= 2) {
								wood -= 2;
								rope -= 2;
								objects[0] = 1;
								printf("Hai costruito la rete per pesci\n");
							} else
								printf("Materiali insufficienti\n");
						} else
							printf("La rete per pesci è stata già costruita\n");
						break;

					case '4':
						if (!objects[1]) {
							if (wood >= 4 && rope >= 1) {
								wood -= 4;
								rope--;
								objects[1] = 1;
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
			while (leave_option != 'Y' && leave_option != 'N') {
				printf(
					"Stai lasciando l' isola: perderai i tuoi progressi. Sei "
					"sicuro di voler procedere? [Y/N]: ");
				scanf(" %c", &leave_option);

				if (leave_option == 'Y') {
					printf("\n");

					return camp_menu(0, castaway_healths, castaway_names,
									 n_castaway, food, water, wood, rope,
									 objects, reveal_positions, key_objects,
									 reveal_lighthouse);
				}
			}
			break;

		// Not needed?
		default:
			break;
	}

	if (go_to_night) {
		for (int i = 0; i < n_castaway; ++i) {
			if (food > 0 && castaway_healths[i] > 0) {
				food--;

				printf("Cibo consumato da naufrago %d\n", castaway_names[i]);
			} else {
				if (castaway_healths[i] > 0) {
					castaway_healths[i] -= 2;

					printf(
						"Il naufrago %d prende 2 danni per mancanza di cibo\n",
						castaway_names[i]);
				}
			}
			if (water > 0 && castaway_healths[i] > 0) {
				water--;

				printf("Acqua consumata da naufrago %d\n", castaway_names[i]);
			} else {
				if (castaway_healths[i] > 0) {
					castaway_healths[i] -= 2;

					printf(
						"Il naufrago %d prende 2 danni per mancanza di acqua\n",
						castaway_names[i]);
				}
			}
			if (castaway_healths[i] <= 0) {
				printf("Il naufrago %d è morto\n", castaway_names[i]);

				for (int j = i; j < n_castaway - 1; ++j) {
					castaway_healths[j] = castaway_healths[j + 1];
					castaway_names[j] = castaway_names[j + 1];
					castaway_healths[j + 1] = 0; //= castaway_healths[i]
					castaway_names[j + 1] = castaway_names[i];
				}

				n_castaway--;
				i--;
			}
		}

		if (objects[0]) {
			food++;
			printf("Grazie alla rete da pesca, hai ottenuto +1 cibo\n");
		}
		if (objects[1]) {
			water++;
			printf("Grazie alla cisterna, hai ottenuto +1 acqua\n");
		}

		day++;
	}

	return camp_menu(day, castaway_healths, castaway_names, n_castaway, food,
					 water, wood, rope, objects, reveal_positions, key_objects,
					 reveal_lighthouse);
}