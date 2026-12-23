#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "new_match.h"

int main() {
	srand(time(NULL));

	printf(
		"Menu Principale:\n"
		"1. Nuova partita\n"
		"2. Crediti\n"
		"3. Esci\n"
		"Seleziona una delle opzioni del menu [1 -3]: ");

	// TODO: Cheats

	// TODO: Keyboard input to allow 1|2|3 + SOS code

	new_match();

	return 0;
}