#include "common.c"

void part1(char* input) {
	StringArray things = array_from_double_lines(slice_from_cstr(input));

	int valid = 0;
	StringSlice slice = things.data[6];
	FOR_LINES(line, slice) {
		int x, y, a, b, c, d, e, f;
		sscanf(line.data, "%dx%d: %d %d %d %d %d %d", &x, &y, &a, &b, &c, &d, &e, &f);
		if (x * y >= (a + b + c + d + e + f) * 9) valid++;
	}

	answer("%d", valid);
}

void part2(char* input) {
	printf("Well, I thought I would be writing a crazy packing solver but apparently the input was incredibly friendly. Maybe at some point I'll take an "
	       "actual crack at this\n");
}
