#include "common.c"

typedef struct Coord {
	int x, y;
} Coord;

long absl(long input) {
	return input < 0 ? -input : input;
}

// uh oh
void part1(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));
	Coord* coords = calloc(grid.length, sizeof(*coords));
	for (int i = 0; i < grid.length; i++) {
		char* line = grid.data[i].data;
		int x = strtol(line, &line, 10);
		int y = strtol(line + 1, NULL, 10);
		coords[i] = (Coord){x, y};
	}

	println("coords = [");
	for (int i = 0; i < grid.length; i++) println("\t[%d, %d]", coords[i].x, coords[i].y);
	println("]");

	long max_area = 0;
	// doing it the stupid way, i'll figure something out for part 2
	for (int i = 0; i < grid.length; i++)
		for (int j = i + 1; j < grid.length; j++) {
			Coord a = coords[i];
			Coord b = coords[j];
			long area = (absl((long)a.x - (long)b.x) + 1) * (absl((long)a.y - (long)b.y) + 1);
			max_area = MAX(max_area, area);
		}

	answer("%ld", max_area);
}

// ok so after like a million years of being confused i finally figured out that the goal is to figure out if the RECTANGLE intersects the line, not the
// rectangle's edges. turns out those two things are different. thumbs up emoji
// i'm not entirely convinced this is correct but it does work so that's probably a good sign
bool is_valid(Coord a, Coord b, Coord* coords, int coords_length) {
	int min_x = MIN(a.x, b.x), min_y = MIN(a.y, b.y);
	int max_x = MAX(a.x, b.x), max_y = MAX(a.y, b.y);

	for (int i = 0; i < coords_length; i++) {
		Coord c = coords[i];
		Coord d = coords[(i + 1) % coords_length];
		int line_min_x = MIN(c.x, d.x), line_min_y = MIN(c.y, d.y);
		int line_max_x = MAX(c.x, d.x), line_max_y = MAX(c.y, d.y);

		if (min_x < line_max_x && max_x > line_min_x && min_y < line_max_y && max_y > line_min_y) return false;
	}

	return true;
}

void part2(char* input) {
	// so unfortunately the points do not form a convex shape :/
	// means you can't just check the corners for being inside
	// i think instead you can check to make sure the lines don't cross?
	StringArray grid = array_from_lines(slice_from_cstr(input));
	Coord* coords = calloc(grid.length, sizeof(*coords));
	for (int i = 0; i < grid.length; i++) {
		char* line = grid.data[i].data;
		int x = strtol(line, &line, 10);
		int y = strtol(line + 1, NULL, 10);
		coords[i] = (Coord){x, y};
	}

	println("coords = [");
	for (int i = 0; i < grid.length; i++) println("\t[%d, %d]", coords[i].x, coords[i].y);
	println("]");

	long max_area = 0;
	// first human ever to write an O(n^3) loop
	for (int i = 0; i < grid.length; i++)
		for (int j = i + 1; j < grid.length; j++) {
			Coord a = coords[i];
			Coord c = coords[j];
			if (!is_valid(a, c, coords, grid.length)) continue;
			long area = (absl((long)a.x - (long)c.x) + 1) * (absl((long)a.y - (long)c.y) + 1);
			println("a = [%d, %d], c = [%d, %d], area = %ld", a.x, a.y, c.x, c.y, area);
			max_area = MAX(max_area, area);
		}

	answer("%ld", max_area);
}
