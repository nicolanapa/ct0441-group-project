#include <stdio.h>
#include "helper/rand_range.h"

int camp_menu(unsigned int day, int castaway_healths[], unsigned int n_castaway, unsigned int food, unsigned int water, unsigned int wood, 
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
			printf("Hai scelto Intraprendi Spedizione\n");
			go_to_night = 1;
			break;

		case '2': //TODO: migliorare tabella e aggiungere controllo Sorgente 
			printf("Hai scelto Raccogli risorse\n");
			for(int i = 0; i < n_castaway; ++i){
				if(castaway_healths[i] >= 3){
					printf(
						"\nIl naufrago %d sta tirando un dado: \n"
						"1: Il naufrago si ferisce: -2 salute\n"
						"2: +2 Legna\n"
						"3: +2 Cibo\n"
						"4: +2 Acqua\n"
						"5: +1 Cibo, +1 Acqua\n"
						"6: +2 Cibo, +2 Acqua\n",
					i);
					int dice_throw_resources = rand_range(1,6);
					printf("Risultato: %d", dice_throw_resources);
					switch(dice_throw_resources){
						case 1:
							castaway_healths[i]-=2;
							break;
						
						case 2:
							wood+=2;
							break;

						case 3:
							food+=2;
							break;
						
						case 4:
							water+=2;
							break;
						
						case 5:
							food+=1;
							water+=1;
							break;
						
						case 6:
							food+=2;
							water+=2;
							break;
						
						default:
							printf(", errore nel tiro del dado\n");
							break;
						
					}
					printf("\n\n");
				}
			}
			go_to_night = 1;
			break;
			
		case '3':
			printf("Hai scelto Riposa\n");
			for(int i = 0; i < n_castaway; ++i){
				castaway_healths[i]+=3;
				if(castaway_healths[i] > 10){
					castaway_healths[i] = 10;
				}
			}
			go_to_night = 1;
			break;
			
		case '4':
			printf("Hai scelto Magazzino e Squadra\n\n");
			for(int i = 0; i < n_castaway; ++i){
				printf("Naufrago %d, salute: %d\n", i+1, castaway_healths[i]);
			}
			printf("Risorse possedute: Cibo %d | Acqua %d | Legna %d | Corda %d\n", food, water, wood, rope);
			printf("Oggetti posseduti: ");
			if(objects[0]){
				printf("\nRete per pesci");
			}
			if(objects[1]){
				printf("\nCisterna");
			}
			if(!objects[0] && !objects[1]){
				printf("Nessuno");
			}
			printf("\n");
			printf("Oggetti chiave posseduti: ");
			if(key_objects[0]){
				printf("\nOlio per la lampada");
			}
			if(key_objects[1]){
				printf("\nLente del faro");
			}
			if(key_objects[2]){
				printf("\nChiave del faro");
			}
			if(!key_objects[0] && !key_objects[1] && !key_objects[2]){
				printf("Nessuno");
			}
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
	int temp_n_castaway = n_castaway;
	if(go_to_night){
		for(int i = 0; i < n_castaway; ++i){
			if(food > 0 && castaway_healths[i] > 0){
				printf("Cibo consumato da naufrago %d\n", i+1);//TEMP
				food--;
			} else castaway_healths[i]-=2;
			if(water > 0 && castaway_healths[i] > 0){
				water--;
			} else castaway_healths[i]-=2;
			if(castaway_healths[i] <= 0){ //TODO: effettuare questo controllo ancbe prima
				printf("Il naufrago %d è morto\n", i+1);//TODO: evitare utlizzo nomi naufraghi morti (Usare array per salvare numeri)
				temp_n_castaway--;
			}
			if(objects[0]){
				food++;
				printf("Grazie alla rete da pesca, hai ottenuto +1 cibo");
			}
			if(objects[1]){
				water++;
				printf("Grazie alla cisterna, hai ottenuto +1 acqua");
			}
		}
		n_castaway = temp_n_castaway;
		day++;
	}
	return camp_menu(day, castaway_healths, n_castaway, food, water, wood, rope, objects, reveal_positions, key_objects, reveal_lighthouse);
}