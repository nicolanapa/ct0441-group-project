<<<<<<< Updated upstream
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "new_match.h"

int main() {
	srand(time(NULL));
	_Bool exit = 0;
	_Bool cheats_on = 0;
	char SOS_code[9] = "...---...";
	int code_count = 0;
	while(!exit){ //used to go back to the selection
		if(!cheats_on){ //cheats off
			printf(
				"Menu Principale:\n"
				"1. Nuova partita\n"
				"2. Crediti\n"
				"3. Esci\n"
				"Seleziona una delle opzioni del menu [1 - 3]: "
			);
			char main_menu_input;
			scanf(" %c",&main_menu_input);
			switch(main_menu_input){
				case '1': 
					new_match(0);
					break;

				case '2':
					printf("nicolanapa & Giulioz07\n");
					break;
		
				case '3':
					exit = 1;
					break;
				case '.':
					if(SOS_code[code_count] == '.'){
						code_count++;
						if(code_count == 9){
							printf("CHEATS ACTIVATED\n");
							cheats_on = 1;
						}
					} else code_count = 0;
					break;
					
				case '-':
					if(SOS_code[code_count] == '-'){
						code_count++;
					} else code_count = 0;
					break;
					
				default: 
					break;
			}
		} else { //cheats on, secret selection
			printf(
				"Menu Principale:\n"
				"1. Nuova partita\n"
				"2. Crediti\n"
				"3. Trucchi\n"
				"4. Esci\n"
				"Seleziona una delle opzioni del menu [1 - 4]: "
			);
			char main_menu_input;
			scanf(" %c",&main_menu_input);
			switch(main_menu_input){
				case '1': 
					new_match(0);
					break;

				case '2':
					printf("nicolanapa & Giulioz07\n");
					break;
				
				case '3':
					new_match(1);
					break;	
				
				case '4':
					exit = 1;
					break;

				default: 
					break;
			}
		}
	}
	return 0;
=======
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "new_match.h"

int main() {
	srand(time(NULL));
	_Bool exit = 0;
	_Bool cheats_on = 0;
	char SOS_code[9] = "...---...";
	int code_count = 0;
	while(!exit){ //used to go back to the selection
		if(!cheats_on){ //cheats off
			printf(
				"Menu Principale:\n"
				"1. Nuova partita\n"
				"2. Crediti\n"
				"3. Esci\n"
				"Seleziona una delle opzioni del menu [1 - 3]: "
			);
			char main_menu_input;
			scanf(" %c",&main_menu_input);
			switch(main_menu_input){
				case '1': 
					new_match(0);
					break;

				case '2':
					printf("nicolanapa & Giulioz07\n");
					break;
		
				case '3':
					exit = 1;
					break;
				case '.':
					if(SOS_code[code_count] == '.'){
						code_count++;
						if(code_count == 9){
							printf("CHEATS ACTIVATED\n");
							cheats_on = 1;
						}
					} else code_count = 0;
					break;
					
				case '-':
					if(SOS_code[code_count] == '-'){
						code_count++;
					} else code_count = 0;
					break;
					
				default: 
					break;
			}
		} else { //cheats on, secret selection
			printf(
				"Menu Principale:\n"
				"1. Nuova partita\n"
				"2. Crediti\n"
				"3. Trucchi\n"
				"4. Esci\n"
				"Seleziona una delle opzioni del menu [1 - 4]: "
			);
			char main_menu_input;
			scanf(" %c",&main_menu_input);
			switch(main_menu_input){
				case '1': 
					new_match(0);
					break;

				case '2':
					printf("nicolanapa & Giulioz07\n");
					break;
				
				case '3':
					new_match(1);
					break;	
				
				case '4':
					exit = 1;
					break;

				default: 
					break;
			}
		}
	}
	return 0;
>>>>>>> Stashed changes
}