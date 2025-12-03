#include "common.c"

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);

	long sum = 0;

	// shitty O(n^2) solution, what do we think is the chance i have to completely
	// redo it for part 2
	FOR_LINES(line, slice) {
		for (char c = '9'; c >= '0'; c--) {
			for (int i = 0; i < line.length - 1; i++) {
				if (line.data[i] == c) {
					char biggest = '0';
					for (int j = i + 1; j < line.length; j++) {
						biggest = MAX(biggest, line.data[j]);
					}
					sum += (biggest - '0') + (c - '0') * 10;
					goto skip; // continue for lines
				}
			}
		}
	skip:
		(void)0;
	}

	answer("%ld", sum);
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);

	long sum = 0;

	long memo[13] = {0};

	// fuck am i really considering dp on the third puzzle????
	// upon further consideration this is silly and unnecessary but
	// i already wrote it and it's funny
	FOR_LINES(line, slice) {
		for (int i = 0; i < line.length; i++) {
			long digit = line.data[line.length - 1 - i] - '0';
			int max_digits = MIN(i, 11);
			for (int j = 0; j < max_digits; j++) digit *= 10;
			for (int j = max_digits + 1; j > 0; j--) {
				println("j : %d, digit: %ld", j, digit);
				memo[j] = MAX(memo[j], memo[j - 1] + digit);
				digit /= 10;
			}
			println("memo: [%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld]", memo[0], memo[1], memo[2], memo[3], memo[4], memo[5], memo[6], memo[7],
			        memo[8], memo[9], memo[10], memo[11], memo[12]);
		}
		sum += memo[12];
		memset(memo, 0, sizeof(memo));
	}

	answer("%ld", sum);
}
