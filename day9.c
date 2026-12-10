// -Wno-switch
#include "common.c"

typedef enum Connections {
	NONE = 0,
	LEFT = 1,
	TOP = 2,
	RIGHT = 4,
	BOTTOM = 8,
} Connections;

typedef struct Coord {
	int x, y;
} Coord;

Connections grid[150][150];
int height = 0;
int width = 0;

Connections index_grid(int x, int y) {
	if (x >= 0 && x < 150 && y >= 0 && y < 150) return grid[y][x];
	return NONE;
}

bool set_grid(int x, int y, Connections c) {
	if (x < 0 || y < 0 || x >= 150 || y >= 150) return false;
	grid[y][x] = c;
	return true;
}

Connections flip(Connections c) {
	Connections r = NONE;
	for (int i = 0; i < 4; i++) {
		if (c & (1 << i)) r |= (1 << ((i + 2) % 4));
	}
	return r;
}

Connections negate(Connections c) {
	Connections r = NONE;
	for (int i = 1; i <= 8; i <<= 1)
		if ((c & i) == 0) r |= i;
	return r;
}

Coord direction_in(Connections c) {
	Coord r = {0};
	if (c & LEFT) r.x -= 1;
	if (c & RIGHT) r.x += 1;
	if (c & TOP) r.y -= 1;
	if (c & BOTTOM) r.y += 1;
	return r;
}

Connections connection_in(int x, int y) {
	if (x * x + y * y != 1) return NONE;
	return 1 << (1 + x + y * (y + 1));
}

Connections parse_con(char i) {
	switch (i) {
	case 'F':
		return RIGHT | BOTTOM;
	case '7':
		return LEFT | BOTTOM;
	case 'J':
		return LEFT | TOP;
	case 'L':
		return RIGHT | TOP;
	case '|':
		return TOP | BOTTOM;
	case '-':
		return LEFT | RIGHT;
	case '.':
		return LEFT | RIGHT | TOP | BOTTOM;
	case '#':
		return NONE;
	default:
		eprintln("unexpected item in bagging area %c", i);
	}
	return NONE;
}

char print_connection(Connections c) {
	switch (c) {
	case LEFT | TOP:
		return 'J';
	case LEFT | RIGHT:
		return '-';
	case LEFT | BOTTOM:
		return '7';
	case RIGHT | TOP:
		return 'L';
	case RIGHT | BOTTOM:
		return 'F';
	case TOP | BOTTOM:
		return '|';
	case TOP:
	case BOTTOM:
	case LEFT:
	case RIGHT:
		return '?';
	case NONE:
		return '#';
	default:
		return '.';
	}
}

void parse_input(char* input) {
	for (int i = 0; input[i + 1] != '\0'; i++) {
		if (input[i] == '\n') {
			height++;
			width = 0;
		} else set_grid(width++, height, parse_con(input[i]));
	}
	height++;
}

int count_connections(Connections c) {
	int r = 0;
	for (int i = 1; i <= 8; i <<= 1)
		if (c & i) r++;
	return r;
}

int position_factor(int x, int y) {
	return 1 + y + x * 1000;
}

int print_cost(Connections c) {
	switch (c) {
	case TOP | BOTTOM:
		return 2;
	case RIGHT | LEFT:
		return 3;
	case RIGHT | BOTTOM:
		return 5;
	case LEFT | BOTTOM:
		return 7;
	case TOP | RIGHT:
		return 11;
	case TOP | LEFT:
		return 13;
	default:
		return 0;
	}
}

long calc_print_cost(void) {
	long r = 0;
	for (int i = 0; i < width; i++)
		for (int j = 0; j < height; j++) {
			r += print_cost(index_grid(i, j)) * position_factor(i, j);
		}
	return r;
}

Coord follow_trace(Coord at, Connections direction) {
	Connections current = index_grid(at.x, at.y);

	while (count_connections(current) == 2) {
		for (Connections dir = 1; dir <= 8; dir <<= 1) {
			if (dir == direction) continue;
			if (current & dir) {
				Coord d = direction_in(dir);
				at = (Coord){at.x + d.x, at.y + d.y};
				current = index_grid(at.x, at.y);
				direction = flip(dir);
				break;
			}
		}
	}

	return at;
}

void fill_in_grid(bool two) {
	bool did_something = true;
	while (did_something) {
		did_something = false;
		for (int i = 0; i < width; i++)
			for (int j = 0; j < height; j++) {
				Connections current = index_grid(i, j);
				if (count_connections(current) <= 2) continue;
				Connections next = current;
				Connections forced = NONE;
				for (Connections dir = 1; dir <= 8; dir <<= 1) {
					if (current & dir) {
						Coord d = direction_in(dir);
						Connections neighbor = index_grid(i + d.x, j + d.y);
						if ((neighbor & flip(dir)) == 0) {
							next &= ~dir;
						} else if (count_connections(neighbor) <= 2) {
							forced |= dir;
						}
					}
				}

				if (count_connections(forced) >= 2) {
					next = forced;
				} else if (two && count_connections(next) > 2 && count_connections(forced) == 1) {
					// so for some reason you only need to check if the trace ends up next to the original point. this problem is A LOT easier once you realize
					// that. i'm not really sure if this is a property of the problem or if the input data is just nice. i tried creating an input this would
					// fail on and couldn't, but also i'm not very smart so i dunno
					Coord d = direction_in(forced);
					Coord other_side = follow_trace((Coord){i + d.x, j + d.y}, flip(forced));
					Connections dif = connection_in(other_side.x - i, other_side.y - j);
					if (dif != NONE) {
						next &= ~dif;
					}
				}

				if (next != current) {
					set_grid(i, j, next);
					println("\nset(%d,%d,%d)", i, j, next);
					for (int i = 0; i < height; i++) {
						for (int j = 0; j < width; j++) print("%c", print_connection(index_grid(j, i)));
						println("");
					}
					did_something = true;
				}
			}
	}
}

void part1(char* input) {
	parse_input(input);
	println("%d x %d", height, width);

	println("grid:");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) print("%c", print_connection(index_grid(j, i)));
		println("");
	}

	fill_in_grid(false);

	println("");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) print("%c", print_connection(index_grid(j, i)));
		println("");
	}

	answer("%ld", calc_print_cost());
}

void part2(char* input) {
	parse_input(input);
	println("%d x %d", height, width);

	println("grid:");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) print("%c", print_connection(index_grid(j, i)));
		println("");
	}

	fill_in_grid(true);

	println("");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) print("%c", print_connection(index_grid(j, i)));
		println("");
	}

	answer("%ld", calc_print_cost());
}
