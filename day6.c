#include "common.c"

#define LIGHTLEN 2500
int lights[LIGHTLEN][4] = {0};

void push_connection(int a, int b) {
	assert(a < LIGHTLEN && b < LIGHTLEN);
	for (int i = 0; i < 4; i++) {
		if (lights[a][i] == 0) {
			lights[a][i] = b;
			goto found;
		}
	}
	eprintln("id '%d' has more than 4 connections?", a);
found:
	for (int i = 0; i < 4; i++) {
		if (lights[b][i] == 0) {
			lights[b][i] = a;
			return;
		}
	}
	eprintln("id '%d' has more than 4 connections?", b);
}

int count_connections(int id) {
	for (int i = 0; i < 4; i++)
		if (lights[id][i] == 0) return i;
	return 4;
}

// god HATES me
#define GRID_SIZE 50
int grid[GRID_SIZE][GRID_SIZE] = {0};
int height = 0;
int width = 0;

bool neighbors_have_id(int x, int y, int id) {
	for (int i = -1; i <= 1; i++)
		for (int j = -(i == 0); j <= (i == 0); j++) {
			int cx = x + i;
			int cy = y + j;
			if (cx < 0 || cy < 0) continue;
			if (grid[cx][cy] == id) return true;
		}
	return false;
}

// tbh i kinda think this is way too complicated, i don't think it's necessary to place all this in memory
void layout_connections(void) {
	int last_id = 0;
	int current_id = 1;
	for (; count_connections(current_id) > 2; current_id++);
	grid[0][width++] = current_id;
	do {
		for (int i = 0; i < 4; i++) {
			int next_id = lights[current_id][i];
			if (next_id == last_id) continue;
			if (count_connections(next_id) < 4) {
				assert(width < GRID_SIZE);
				last_id = current_id;
				grid[0][width++] = current_id = next_id;
				break;
			}
		}
	} while (count_connections(current_id) > 2);
	println("width: %d", width);

	for (height = 1;; height++) {
		for (int y = 0; y < width; y++) {
			int checking_id = grid[height - 1][y];
			for (int i = 0; i < 4; i++) {
				int to_place = lights[checking_id][i];
				if (to_place == 0) {
					eprintln("Why have we hit this case?? %d -> %d", checking_id, to_place);
					abort();
				}
				if (!neighbors_have_id(height - 1, y, to_place)) {
					assert(height < GRID_SIZE);
					grid[height][y] = to_place;
					break;
				}
			}
		}
		if (count_connections(grid[height][width - 1]) == 2) {
			height++;
			break;
		}
	}
	println("height: %d", height);
}

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);
	FOR_LINES(line, slice) {
		char* p;
		int initial = strtoll(line.data, &p, 10);
		while (p[0] == '-' || p[0] == ',') {
			push_connection(initial, strtoll(p + 1, &p, 10));
		}
	}

	layout_connections();

	for (int i = 0; i < 3; i++) {
		print("[");
		for (int j = 0; j < 3; j++) print("%d, ", grid[i][j]);
		println("]");
	}

	answer("%d", grid[height / 2][width / 2]);
}

void coordinates_of(int id, int* x, int* y) {
	for (*y = 0; *y < height; (*y)++)
		for (*x = 0; *x < width; (*x)++)
			if (grid[*y][*x] == id) return;
	eprintln("couldn't find id %d", id);
	abort();
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);
	FOR_LINES(line, slice) {
		char* p;
		int initial = strtoll(line.data, &p, 10);
		while (p[0] == '-' || p[0] == ',') {
			push_connection(initial, strtoll(p + 1, &p, 10));
		}
	}

	layout_connections();

	for (int i = 0; i < 3; i++) {
		print("[");
		for (int j = 0; j < 3; j++) print("%d, ", grid[i][j]);
		println("]");
	}

	int x1, x2, y1, y2, x2026, y2026;
	coordinates_of(1, &x1, &y1);
	coordinates_of(2, &x2, &y2);
	coordinates_of(2026, &x2026, &y2026);

	int tx1 = 47, ty1 = 30, tx2 = 29, ty2 = 59;

	println("1: %d, %d\n2: %d, %d\n", x1, y1, x2, y2);

	// this whole thing GENUINELY might not work lol
	int tdx = tx2 - tx1;
	int tdy = ty2 - ty1;
	int dx = x2 - x1;
	int dy = y2 - y1;
	int dx2026 = x2026 - x1;
	int dy2026 = y2026 - y1;
	if (dx == tdx || dx == -tdx) {
		if (dx == -tdx) dx2026 *= -1;
		if (dy == -tdy) dx2026 *= -1;
	} else {
		dx2026 ^= dy2026;
		dy2026 ^= dx2026;
		dx2026 ^= dy2026;
		if (dx == -tdy) dy2026 *= -1;
		if (dy == -tdx) dx2026 *= -1;
	}

	answer("%d,%d", tx1 + dx2026, ty1 + dy2026);
}
