#include <stdio.h>

int camp_menu(unsigned char day /*day and similar parameters?*/) {
	// TODO: Check each day if
	// day == 31 || every castaway has 0 HP
	// if true display "GAME OVER" and end the match
	if (day == 2) {
		return 0;
	}

	printf(
		"\n\nGiorno %d su 30 | Naufraghi vivi: %d\n"
		"Various objects...\n"
		"Oggetti chiave trovati: ...\n"
		"Menu dell'Accampamento:\n"
		"1. Intraprendi una spedizione\n"
		"2. Raccogli risorse nelle vicinanze\n"
		"3. Riposa\n"
		"4. Magazzino e Squadra\n"
		"5. Laboratorio\n"
		"6. Esci\n"
		"Seleziona una delle opzioni del menu [1 -6]: ",
		day, 4);

	// TODO: Wait for User Input

	// camp_menu recursive?
	return camp_menu(++day);
}