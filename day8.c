#include "common.c"

typedef struct Junction {
	long x, y, z;
} Junction;

typedef struct JunctionArray {
	Junction* data;
	int capacity, length;
} JunctionArray;

typedef struct JunctionConnection {
	int a, b;
	long distance;
} JunctionConnection;

// i was using something different but it used like, a gigabyte of memory
// using an array makes it way better, tho it still uses a pretty significant amount
// i'm surprised it's so fast, i would have expected it to spend a lot of time
// in circuit_contains
typedef IntArray Circuit;

int sort(const void* a, const void* b) {
	if (((JunctionConnection*)a)->distance < ((JunctionConnection*)b)->distance) return -1;
	if (((JunctionConnection*)a)->distance > ((JunctionConnection*)b)->distance) return 1;
	return 0;
}

bool circuit_contains(Circuit* c, int j1, int j2) {
	for (int i = 0; i < c->length; i++)
		if (c->data[i] == j1 || c->data[i] == j2) return true;
	return false;
}

void circuit_fuze(Circuit* c1, Circuit* c2) {
	for (int i = 0; i < c2->length; i++) {
		if (circuit_contains(c1, c2->data[i], -1)) continue;
		VEC_PUSH((*c1), c2->data[i]);
	}
}

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);
	JunctionArray junctions = {0};
	FOR_LINES(line, slice) {
		long x = strtol(line.data, &line.data, 10);
		long y = strtol(line.data + 1, &line.data, 10);
		long z = strtol(line.data + 1, &line.data, 10);

		Junction j = {x, y, z};
		VEC_PUSH(junctions, j);
	}
	println("%d", junctions.length);

	int connections_length = (junctions.length - 1) * junctions.length / 2;
	JunctionConnection* connections = calloc(connections_length, sizeof(*connections));

	int connections_i = 0;
	for (int i = 0; i < junctions.length; i++)
		for (int j = i + 1; j < junctions.length; j++) {
			Junction ja = junctions.data[i];
			Junction jb = junctions.data[j];
			long distance = (ja.x - jb.x) * (ja.x - jb.x) + (ja.y - jb.y) * (ja.y - jb.y) + (ja.z - jb.z) * (ja.z - jb.z);
			assert(connections_i < connections_length);
			connections[connections_i++] = (JunctionConnection){.a = i, .b = j, .distance = distance};
		}

	qsort(connections, connections_length, sizeof(*connections), sort);

	println("connections = [");
	for (int i = 0; i < 10; i++) {
		println("\t{ %d, %d, %ld }", connections[i].a, connections[i].b, connections[i].distance);
	}
	println("\t...\n]");

	int circuits_length = junctions.length;
	Circuit* circuits = calloc(circuits_length, sizeof(*circuits));
	for (int i = 0; i < junctions.length; i++) {
		Circuit c = {0};
		VEC_PUSH(c, i);
		circuits[i] = c;
	}

	for (int i = 0; i < 1000; i++) {
		JunctionConnection c = connections[i];
		int primary_connection = -1;
		for (int i = 0; i < circuits_length; i++) {
			if (circuit_contains(&circuits[i], c.a, c.b)) {
				if (primary_connection == -1) primary_connection = i;
				else {
					circuit_fuze(&circuits[primary_connection], &circuits[i]);
					circuits[i] = circuits[--circuits_length];
				}
			}
		}
	}

	int a = -1, b = -1, c = -1;
	for (int i = 0; i < circuits_length; i++) {
		int length = circuits[i].length;
		if (length >= a) {
			c = b;
			b = a;
			a = length;
		} else if (length >= b) {
			c = b;
			b = length;
		} else if (length >= c) {
			c = length;
		}
	}

	answer("%d", a * b * c);
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);
	JunctionArray junctions = {0};
	FOR_LINES(line, slice) {
		long x = strtol(line.data, &line.data, 10);
		long y = strtol(line.data + 1, &line.data, 10);
		long z = strtol(line.data + 1, &line.data, 10);

		Junction j = {x, y, z};
		VEC_PUSH(junctions, j);
	}
	println("%d", junctions.length);

	int connections_length = (junctions.length - 1) * junctions.length / 2;
	JunctionConnection* connections = calloc(connections_length, sizeof(*connections));

	int connections_i = 0;
	for (int i = 0; i < junctions.length; i++)
		for (int j = i + 1; j < junctions.length; j++) {
			Junction ja = junctions.data[i];
			Junction jb = junctions.data[j];
			long distance = (ja.x - jb.x) * (ja.x - jb.x) + (ja.y - jb.y) * (ja.y - jb.y) + (ja.z - jb.z) * (ja.z - jb.z);
			assert(connections_i < connections_length);
			connections[connections_i++] = (JunctionConnection){.a = i, .b = j, .distance = distance};
		}

	qsort(connections, connections_length, sizeof(*connections), sort);

	println("connections = [");
	for (int i = 0; i < 10; i++) {
		println("\t{ %d, %d, %ld }", connections[i].a, connections[i].b, connections[i].distance);
	}
	println("\t...\n]");

	int circuits_length = junctions.length;
	Circuit* circuits = calloc(circuits_length, sizeof(*circuits));
	for (int i = 0; i < junctions.length; i++) {
		Circuit c = {0};
		VEC_PUSH(c, i);
		circuits[i] = c;
	}

	int ans = 0;
	for (int i = 0; i < connections_length; i++) {
		JunctionConnection c = connections[i];
		int primary_connection = -1;
		for (int i = 0; i < circuits_length; i++) {
			if (circuit_contains(&circuits[i], c.a, c.b)) {
				if (primary_connection == -1) primary_connection = i;
				else {
					circuit_fuze(&circuits[primary_connection], &circuits[i]);
					circuits[i--] = circuits[--circuits_length];
				}
			}
		}
		if (circuits_length == 1) {
			ans = junctions.data[c.a].x * junctions.data[c.b].x;
			break;
		}
	}

	answer("%d", ans);
}
