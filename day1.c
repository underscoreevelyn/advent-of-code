#include "common.c"

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int dial = 50;
	int zeros = 0;
	FOR_LINES(line, slice) {
		int sign = (line.data[0] == 'R') ? 1 : -1;
		int n = strtoll(line.data + 1, NULL, 0);
		dial = (dial + 100 + n * sign) % 100;
		if (dial == 0) zeros++;
	}

	answer("%d", zeros);
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int dial = 50;
	int zeros = 0;
	FOR_LINES(line, slice) {
		int sign = (line.data[0] == 'R') ? 1 : -1;
		int n = strtoll(line.data + 1, NULL, 0);
		zeros += n / 100;
		n = n % 100;
		if (dial != 0 && ((sign == -1 && n >= dial) || (sign == 1 && n >= 100 - dial))) {
			zeros++;
			println("%.*s", line.length, line.data);
		}
		dial = (dial + 100 + n * sign) % 100;
	}

	answer("%d", zeros);
}
