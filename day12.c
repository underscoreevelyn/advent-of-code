#include "astar.c"
#include "common.c"

typedef enum Direction {
	MIN_DIR = 0,
	LEFT = 0,
	UP,
	RIGHT,
	DOWN,
	MAX_DIR
} Direction;

Direction flip(Direction d) {
	return (d + MAX_DIR / 2) % MAX_DIR;
}

typedef struct Connection {
	long distance_to[4];
} Connection;

typedef struct Room {
	StringArray recurse;
	StringArray mundane;
	// the interface here is a lil weird, it's [side of room you enter][side of next room you enter]
	// going straight across the room from left to right is [0][0]
	Connection connections[4];
} Room;

typedef struct Coord {
	int x, y;
} Coord;

Coord cardinals[4] = {[DOWN] = {1, 0}, [UP] = {-1, 0}, [RIGHT] = {0, 1}, [LEFT] = {0, -1}};

Coord zero = {0};

bool eq_coord(Coord a, Coord b) {
	return a.x == b.x && a.y == b.y;
}

Coord add_coord(Coord a, Coord b) {
	return (Coord){a.x + b.x, a.y + b.y};
}
Coord mul_coord(Coord a, int b) {
	return (Coord){a.x * b, a.y * b};
}

#define nrooms ('z' - '0' + 1)
Room rooms[nrooms] = {0};

#define room_at(c) (rooms[((unsigned char)(c - '0')) & 0x7f])

Coord naive_search(int grid_size, char grid[grid_size][grid_size], Coord start, Coord direction) {
	if (start.x < 0 || start.x >= grid_size || start.y < 0 || start.y >= grid_size) {
		return add_coord(start, mul_coord(direction, -1));
	}
	if (grid[start.x][start.y] == '#') return (Coord){0};

	for (int i = 0; i < 4; i++) {
		Coord d = cardinals[i];
		if (eq_coord(d, mul_coord(direction, -1))) continue;
		Coord c = naive_search(grid_size, grid, add_coord(start, d), d);
		if (c.x != 0 || c.y != 0) return c;
	}
	return (Coord){0};
}

long naive_distance(StringArray grid, Coord start, Direction incoming, Direction desired_outgoing, long so_far) {
	if (start.x < 0 || start.y < 0 || start.x >= grid.length || start.y >= grid.length) {
		if (incoming == desired_outgoing) return so_far;
		return -1;
	}
	if (grid.data[start.x].data[start.y] == '#') return -1;

	for (Direction next = MIN_DIR; next < MAX_DIR; next++) {
		if (next == flip(incoming)) continue;
		Coord d = cardinals[next];
		int r = naive_distance(grid, add_coord(start, d), next, desired_outgoing, so_far + 1);
		if (r != -1) return r;
	}

	return -1;
}

void parse_input(char* input) {
	StringArray bits = array_from_double_lines(slice_from_cstr(input));
	assert(bits.length % 3 == 0);

	for (int i = 0; i < bits.length; i += 3) {
		StringSlice room = bits.data[i];
		StringSlice recurse = bits.data[i + 1];
		StringSlice mundane = bits.data[i + 2];

		split_by_delimiter(&room, ' ');
		Room r = {
		    .recurse = array_from_lines(recurse),
		    .mundane = array_from_lines(mundane),
		    .connections = {0},
		};

		int size = r.recurse.length;
		for (Direction i = MIN_DIR; i < MAX_DIR; i++) {
			Coord d = cardinals[i];
			Coord start = {
			    (d.x == 0) ? size / 2 : ((d.x == 1) ? 0 : size - 1),
			    (d.y == 0) ? size / 2 : ((d.y == 1) ? 0 : size - 1),
			};
			for (Direction j = MIN_DIR; j < MAX_DIR; j++) {
				r.connections[i].distance_to[j] = naive_distance(r.mundane, start, i, j, 0);
			}
		}

		room_at(room.data[1]) = r;
	}
}

// i had a feeling the data would be structured in a way that would make this significantly easier, so i poked at it a little. turns out i was right, running
// this function reveals that recursive maps will only every have entrances/exits in the middle of their sides, and there aren't any cylces, at least at the
// base level.
void poke_data(void) {
	Room r = room_at('T');
	int doubled = r.recurse.length * r.recurse.length;
	char (*expanded)[doubled] = calloc(doubled, doubled);

	for (int k = 0; k < nrooms; k++) {
		r = rooms[k];
		if (r.recurse.data == NULL) continue;

		for (int i = 0; i < r.recurse.length; i++)
			for (int j = 0; j < r.recurse.length; j++) {
				Room next = room_at(r.recurse.data[i].data[j]);
				for (int x = 0; x < r.recurse.length; x++)
					for (int y = 0; y < r.recurse.length; y++) {
						expanded[i * r.recurse.length + x][j * r.recurse.length + y] = next.mundane.data[x].data[y];
					}
			}

		for (int i = 0; i < doubled; i++) {
			for (int j = 0; j < 4; j++) {
				Coord d = cardinals[j];
				Coord start = {
				    (d.x == 0) ? i : ((d.x == 1) ? 0 : doubled - 1),
				    (d.y == 0) ? i : ((d.y == 1) ? 0 : doubled - 1),
				};
				Coord c = naive_search(doubled, expanded, start, d);
				if (!eq_coord(c, zero)) println("%d,%d -> %d,%d", start.x, start.y, c.x, c.y);
			}
		}
	}
}

void free_state(AStarState state, void* user_data) {
	free(state.data);
}
long heuristic(AStarState state, void* user_data) {
	return 0;
}

typedef struct State {
	Coord c;
	Direction d;
} State;

AStarEdge* next_state(AStarState state, void* user_data) {
	static AStarEdge next_state[4] = {[3] = {.cost = -2}};
	int nexti = 0;
	Room* current_room = user_data;
	State* current_state = state.data;

	if (current_state->c.x < 0 || current_state->c.y < 0 || current_state->c.x >= current_room->recurse.length ||
	    current_state->c.y >= current_room->recurse.length)
		return &(next_state[3]);

	for (Direction outgoing = MIN_DIR; outgoing < MAX_DIR; outgoing++) {
		if (outgoing == flip(current_state->d)) continue;
		State* new_state = malloc(sizeof(*new_state));
		new_state->c = add_coord(current_state->c, cardinals[outgoing]);
		new_state->d = outgoing;
		long cost = room_at(current_room->recurse.data[current_state->c.x].data[current_state->c.y]).connections[current_state->d].distance_to[outgoing];
		if (cost < 0) continue;

		next_state[nexti++] = (AStarEdge){
		    .state = {new_state, sizeof(*new_state)},
		    .cost = cost,
		};
	}

	next_state[nexti].cost = -2;
	return next_state;
}

void recurse_once(void) {
	Connection new_connections[nrooms][4] = {0};

	for (int i = 0; i < nrooms; i++) {
		Room r = rooms[i];
		if (r.mundane.data == NULL) continue;

		for (Direction incoming = MIN_DIR; incoming < MAX_DIR; incoming++) {
			for (Direction outgoing = MIN_DIR; outgoing < MAX_DIR; outgoing++) {
				if (incoming == flip(outgoing)) new_connections[i][incoming].distance_to[outgoing] = -1;
				else {
					Coord d = cardinals[incoming];
					size_t state_size = sizeof(State);

					State* start = malloc(state_size);
					*start = (State){{
					                     (d.x == 0) ? r.mundane.length / 2 : ((d.x == 1) ? 0 : r.mundane.length - 1),
					                     (d.y == 0) ? r.mundane.length / 2 : ((d.y == 1) ? 0 : r.mundane.length - 1),
					                 },
					                 incoming};
					State* end = malloc(state_size);
					d = cardinals[outgoing];
					*end = (State){{
					                   (d.x == 0) ? r.mundane.length / 2 : ((d.x == -1) ? -1 : r.mundane.length),
					                   (d.y == 0) ? r.mundane.length / 2 : ((d.y == -1) ? -1 : r.mundane.length),
					               },
					               outgoing};

					AStarState endstate = {end, state_size};

					// technically a*/technically dijkstra because i didn't write a heuristic is overkill here, but i didn't want to bother struggling with bfs
					// when i can just use this thing i already wrote for day 10 or whenever
					new_connections[i][incoming].distance_to[outgoing] =
					    astar((AStarState){start, state_size}, &endstate, 1, next_state, rooms + i, heuristic, NULL, free_state, NULL);
				}
			}
		}
	}

	for (int i = 0; i < nrooms; i++) {
		memcpy(rooms[i].connections, new_connections[i], sizeof(new_connections[i]));
	}
}

void part1(char* input) {
	parse_input(input);

	// recurse 9 times instead of 8, so that we don't need to search the final board
	for (int i = 0; i < 9; i++) recurse_once();

	answer("%ld", room_at('T').connections[2].distance_to[2] - 1);
}

void part2(char* input) {
	(void)input;

	printf("yaaaaaaaaaaay!!!!!!!!!!!!!!!!!");
}
