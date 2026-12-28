#include <stdio.h>

int camp_menu(unsigned int day, unsigned int castaway_healths[], unsigned int n_castaway, unsigned int food, unsigned int water, unsigned int wood, 
	unsigned int rope, _Bool objects[], _Bool reveal_positions, _Bool key_objects[], _Bool reveal_lighthouse) {
	if (day == 0) {
		return 0;
	}
	if (day == 31){
		printf("La stagione degli uragani è arrivata, ");
		printf("GAME OVER\n");
		return camp_menu(0, castaway_healths, n_castaway, food, water, wood, rope, objects, reveal_positions, key_objects, reveal_lighthouse);
	}
	int count_dead_castaways = 0;
	for (int i = 0; i < n_castaway; ++i){
		if(castaway_healths[i] == 0){
			count_dead_castaways++;
		}
	}
	if (count_dead_castaways == n_castaway){
		printf("Nessun naufrago è sopravvissuto, ");
		printf("GAME OVER\n");
		return camp_menu(0, castaway_healths, n_castaway, food, water, wood, rope, objects, reveal_positions, key_objects, reveal_lighthouse);
	}
	int n_key_objects = 0;
	for (int i = 0; i < 3; ++i){
		if(key_objects[i] == 1){
			n_key_objects++;
		}
	}
	printf(
		"\n\nGiorno %d su 30 | Naufraghi vivi: %d\n"
		"Cibo %d | Acqua %d | Legna %d | Corda %d\n"
		"Oggetti chiave trovati: %d\n"//TODO: inserire nomi anziché numero
		"Menu dell'Accampamento:\n"
		"1. Intraprendi una spedizione\n"
		"2. Raccogli risorse nelle vicinanze\n"
		"3. Riposa\n"
		"4. Magazzino e Squadra\n"
		"5. Laboratorio\n"
		"6. Esci\n"
		"Seleziona una delle opzioni del menu [1 - 6]: ",
		day, n_castaway, food, water, wood, rope, n_key_objects
	);
	unsigned char camp_menu_input;
	int choosen_castaway = 0;
	unsigned char leave_option = 'D';
	_Bool go_to_night = 0;
	scanf(" %c", &camp_menu_input);
	switch(camp_menu_input){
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
			printf("Hai scelto Intraprendi Spedizione");
			day++;
			break;

		case '2':
			printf("Hai scelto Raccogli risorse\n");
			day++;
			break;
			
		case '3':
			printf("Hai scelto Riposa\n");
			day++;
			break;
			
		case '4':
			printf("Hai scelto Magazzino e Squadra\n");
			break;
			
		case '5':
			printf("Hai scelto Laboratorio\n");
			break;
				
		case '6':
			while(leave_option != 'Y' && leave_option != 'N'){
				printf("Stai lasciando l' isola: perderai i tuoi progressi. Sei sicuro di voler procedere? [Y/N]: ");
				scanf(" %c", &leave_option);
				if(leave_option == 'Y'){
					printf("\n");
					return camp_menu(0, castaway_healths, n_castaway, food, water, wood, rope, objects, reveal_positions, key_objects, reveal_lighthouse);
				}
			}
			break;

		default: 
			break;
	}
	return camp_menu(day, castaway_healths, n_castaway, food, water, wood, rope, objects, reveal_positions, key_objects, reveal_lighthouse);
}