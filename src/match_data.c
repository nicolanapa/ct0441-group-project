// Max number: 255; only one byte
unsigned char castaway_counter = 0;

/* TODO: map matrix
struct map[9][9] = {
	status: 0 (hidden) | 1 (revealed) | 2 (visited),
	type: "camp" | "beach" |
			random choice from ["forest", "swamp", "hill",
			 "spring", "trail"] | special
} where camp = [4][4],
		beach = [0...8][0], [0][0...8], [8][0...8], [0...8][8],
        special: shipwreck and lighthouse, found in one of the beach tiles
                 coral_cave and jaguar_den, found at distance x >= 3 from camp

After map generation => make 2 beach tiles become of type shipwreck and lighthouse,
make 2 normal tiles become of type coral_cave and jaguar_den,
make sure that there's at least 1 spring
*/

struct location {
	int status : 2; // 2^2 values = 4 possible values by using bit fields
	char type[];
};

struct location map[9][9];