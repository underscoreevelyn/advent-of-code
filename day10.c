#include "astar.c"
#include "common.c"

typedef struct Coord {
	int x, y;
} Coord;

typedef struct CoordArray {
	Coord* data;
	int length, capacity;
} CoordArray;

typedef struct GridRow {
	int* data;
	int length, capacity;
} GridRow;
typedef struct Grid {
	GridRow* data;
	int length, capacity;
} Grid;

Grid parse_grid(StringSlice board, CoordArray* robots, CoordArray* shelters) {
	Grid g = {0};
	FOR_LINES(line, board) {
		GridRow row = {0};
		for (int i = 0; i < line.length; i++) {
			switch (line.data[i]) {
			case '#':
				VEC_PUSH(row, -1);
				break;
			case '@':
			case 'S':
				(void)0;
				CoordArray* target = (line.data[i] == '@') ? robots : shelters;
				Coord c = {g.length, i};
				VEC_PUSH((*target), c);
			case '.':
				VEC_PUSH(row, 0);
				break;
			}
		}
		VEC_PUSH(g, row);
	}

	return g;
}

Coord cardinals[4] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

// i feel like i should just do some kind of a* right now to preempt part2
// god fucking dammit i was right
int length_between(Grid grid, Coord start, Coord end) {
	int path_length = 1;
	CoordArray to_check = {0};
	CoordArray next = {0};
	VEC_PUSH(to_check, start);

	while (to_check.length > 0) {
		for (int i = 0; i < to_check.length; i++) {
			Coord checking = to_check.data[i];
			if (checking.x == end.x && checking.y == end.y) return path_length - 1;

			grid.data[checking.x].data[checking.y] = path_length;

			for (int j = 0; j < 4; j++) {
				Coord d = cardinals[j];
				Coord possible_next = {checking.x + d.x, checking.y + d.y};
				if (grid.data[possible_next.x].data[possible_next.y] == 0) VEC_PUSH(next, possible_next);
			}
		}

		CoordArray tmp = to_check;
		to_check = next;
		next = tmp;
		next.length = 0;
		path_length++;
	}

	eprintln("Couldn't find a path???");
	return -1;
}

long solve_board(StringSlice board) {
	CoordArray robots = {0};
	CoordArray shelters = {0};
	Grid grid = parse_grid(board, &robots, &shelters);
	assert(robots.length == shelters.length);
	long r = 0;

	for (int i = 0; i < robots.length; i++) {
		int l = length_between(grid, robots.data[i], shelters.data[i]);
		println("length: %d", l);
		r += l;
	}

	return r;
}

typedef struct AState {
	int robot_length;
	Coord robots[];
} AState;

AStarEdge* next_state(AStarState state, void* user_data) {
	static AStarEdge next_states[5] = {{.cost = 1}, {.cost = 1}, {.cost = 1}, {.cost = 1}, {.cost = -2}};
	Grid* grid = user_data;
	AState* curstate = state.data;
	size_t state_size = state.size;

	for (int i = 0; i < 4; i++) {
		Coord d = cardinals[i];
		AState* next = malloc(state_size);
		next->robot_length = curstate->robot_length;
		for (int j = 0; j < curstate->robot_length; j++) {
			Coord current = curstate->robots[j];
			Coord next_coord = {current.x + d.x, current.y + d.y};
			if (grid->data[next_coord.x].data[next_coord.y] != -1) {
				next->robots[j] = next_coord;
			} else next->robots[j] = current;
		}

		next_states[i].state = (AStarState){next, state_size};
	}

	return next_states;
}

int abs(int x) {
	return (x < 0) ? -x : x;
}

long heuristic(AStarState state, void* user_data) {
	Grid* grid = user_data;
	AState* curstate = state.data;

	int r = 0;
	for (int i = 0; i < curstate->robot_length; i++) {
		Coord c = curstate->robots[i];
		r = MAX(r, grid->data[c.x].data[c.y]);
	}

	return r;
}

void free_state(AStarState state, void* _user_data) {
	free(state.data);
}

void calc_distances(Grid grid, Coord start) {
	CoordArray next = {0};
	CoordArray cur = {0};
	int distance = 0;
	VEC_PUSH(cur, start);

	while (cur.length > 0) {
		for (int i = 0; i < cur.length; i++) {
			Coord now = cur.data[i];
			grid.data[now.x].data[now.y] = distance;
			for (int j = 0; j < 4; j++) {
				Coord d = cardinals[j];
				Coord n = {now.x + d.x, now.y + d.y};
				if (grid.data[n.x].data[n.y] == 0) {
					VEC_PUSH(next, n);
				}
			}
		}
		CoordArray tmp = next;
		next = cur;
		cur = tmp;
		next.length = 0;
		distance++;
	}

	grid.data[start.x].data[start.y] = 0;
}

long solve_board2(StringSlice board) {
	CoordArray robots = {0};
	CoordArray shelters = {0};

	Grid grid = parse_grid(board, &robots, &shelters);
	for (int i = 0; i < shelters.length; i++) calc_distances(grid, shelters.data[i]);
	assert(robots.length == shelters.length);

	size_t state_size = sizeof(AState) + sizeof(Coord) * robots.length;
	println("state_size: %ld", state_size);
	AState* start_state = malloc(state_size);
	AState* end_state = malloc(state_size);
	start_state->robot_length = end_state->robot_length = robots.length;
	memcpy(start_state->robots, robots.data, sizeof(start_state->robots[1]) * start_state->robot_length);
	memcpy(end_state->robots, shelters.data, sizeof(end_state->robots[1]) * end_state->robot_length);

	AStarState start = {.data = start_state, .size = state_size};
	AStarState end = {.data = end_state, .size = state_size};

	println("h: %ld", heuristic(start, &grid));

	return astar(start, &end, 1, next_state, &grid, heuristic, &grid, free_state, NULL);
}

void part1(char* input) {
	StringArray fields = array_from_double_lines(slice_from_cstr(input));

	long ans = 1;
	for (int i = 0; i < fields.length; i++) ans *= solve_board(fields.data[i]);

	answer("%ld", ans);
}

void part2(char* input) {
	StringArray fields = array_from_double_lines(slice_from_cstr(input));

	long ans = 1;
	for (int i = 0; i < fields.length; i++) {
		long a = solve_board2(fields.data[i]);
		println("length: %ld", a);
		ans *= a;
	}

	answer("%ld", ans);
}
