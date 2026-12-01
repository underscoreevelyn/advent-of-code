#include "common.c"
#include <stdlib.h>

int compare(const void* a, const void* b) {
	return ((int*)b)[1] - ((int*)a)[1];
}

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int counts[1000][2] = {0};
	for (int i = 0; i < 1000; i++) counts[i][0] = i;

	FOR_LINES(line, slice) {
		int id = parse_slice_int(line);
		counts[id][1]++;
	}

	qsort(counts, 1000, sizeof(counts[0]), compare);

	answer("%d", counts[0][0] * counts[1][0] * counts[2][0]);
}

int compare2(const void* a, const void* b) {
	const int* a2 = a;
	const int* b2 = b;
	if (a2[1] == 0) return 1;
	if (b2[1] == 0) return -1;
	return a2[1] - b2[1];
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int counts[1000][2] = {0};
	for (int i = 0; i < 1000; i++) counts[i][0] = i;

	FOR_LINES(line, slice) {
		int id = parse_slice_int(line);
		counts[id][1]++;
	}

	qsort(counts, 1000, sizeof(counts[0]), compare2);

	answer("%d", counts[0][0] * counts[1][0] * counts[2][0]);
}
