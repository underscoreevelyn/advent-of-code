#include "common.c"

void part1(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));

	int splits = 0;
	int starting_i = 1;
	for (int i = 0; i < grid.length; i++)
		for (int j = 0; j < grid.data[0].length; j++)
			if (grid.data[i].data[j] == 'S') {
				grid.data[i].data[j] = '|';
				starting_i = i + 1;
				goto break_double_for;
			}
break_double_for:

	for (int i = starting_i; i < grid.length; i++) {
		for (int j = 0; j < grid.data[0].length; j++) {
			if (grid.data[i].data[j] == '|') continue;
			if (grid.data[i - 1].data[j] == '|') {
				if (grid.data[i].data[j] == '^') {
					// not checking j here because i know there's always free space in the input
					// (and if i tried there'd be an off by one i wouldn't catch)
					grid.data[i].data[j - 1] = '|';
					grid.data[i].data[j + 1] = '|';
					splits++;
				} else {
					grid.data[i].data[j] = '|';
				}
			}
		}
	}

	answer("%d", splits);
}

void part2(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));
	LongArray timelines = {0};
	for (int j = 0; j < grid.data[0].length; j++) {
		VEC_PUSH(timelines, 0);
	}
	assert(grid.data[0].length == timelines.length);

	int starting_i = 1;
	for (int i = 0; i < grid.length; i++)
		for (int j = 0; j < grid.data[0].length; j++)
			if (grid.data[i].data[j] == 'S') {
				timelines.data[j] = 1;
				starting_i = i + 1;
				goto break_double_for;
			}
break_double_for:

	for (int i = starting_i; i < timelines.length; i++) {
		for (int j = 0; j < timelines.length; j++) {
			if (grid.data[i].data[j] == '^') {
				// not checking j here because i know there's always free space in the input
				// (and if i tried there'd be an off by one i wouldn't catch)
				timelines.data[j - 1] += timelines.data[j];
				timelines.data[j + 1] += timelines.data[j];
				timelines.data[j] = 0;
			}
		}
	}

	long total_timelines = 0;
	for (int j = 0; j < timelines.length; j++) total_timelines += timelines.data[j];

	answer("%ld", total_timelines);
}
