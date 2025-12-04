#include "common.c"

long remove_paper(StringArray roll_array) {
	long sum = 0;

	for (int x = 0; x < roll_array.length; x++)
		for (int y = 0; y < roll_array.data[0].length; y++) {
			if (roll_array.data[x].data[y] == '.') continue;

			int rolls = 0;

			for (int dx = -1; dx <= 1; dx++)
				for (int dy = -1; dy <= 1; dy++) {
					int new_x = dx + x, new_y = dy + y;
					if (new_x < 0 || new_y < 0 || new_x >= roll_array.length || new_y >= roll_array.data[0].length) continue;
					if (roll_array.data[new_x].data[new_y] != '.') rolls++;
				}

			if (rolls < 5) {
				sum++;
				roll_array.data[x].data[y] = 'x';
			}
		}

	for (int x = 0; x < roll_array.length; x++)
		for (int y = 0; y < roll_array.data[0].length; y++)
			if (roll_array.data[x].data[y] == 'x') roll_array.data[x].data[y] = '.';

	return sum;
}

void part1(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));

	long sum = remove_paper(grid);

	answer("%ld", sum);
}

void part2(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));

	long sum = 0;

	long this_iter = 0;

	do {
		this_iter = remove_paper(grid);
		sum += this_iter;
	} while (this_iter > 0);

	answer("%ld", sum);
}
