#include "common.c"

void part1(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));
	// you think the brute force will work for this one?
	int height = grid.length;
	int width = grid.data[0].length;
	int ans = 0;
	for (int x = 0; x < height; x++)
		for (int y = 0; y < width; y++) {
			if (grid.data[x].data[y] != '#') continue;
			for (int i = 1; i < MIN(height - x, width - y); i++) {
				if (grid.data[x + i].data[y] == '#' && grid.data[x].data[y + i] == '#' && grid.data[x + i].data[y + i] == '#') ans++;
			}
		}

	answer("%d", ans);
}

bool square_question_mark(StringArray grid, int x, int y, int i, int j, int w, int h) {
	int newx = x + i;
	int newy = y + j;
	for (int _ = 0; _ < 3; _++) {
		if (newx < 0 || newx >= w || newy < 0 || newy >= h) return false;
		if (grid.data[newx].data[newy] != '#') return false;
		int tmp = i;
		i = -j;
		j = tmp;
		newx += i;
		newy += j;
	}

	return true;
}

void part2(char* input) {
	StringArray grid = array_from_lines(slice_from_cstr(input));
	// wait can i just brute force it again? lol?
	// tbf it is n^4 now lmao
	int height = grid.length;
	int width = grid.data[0].length;
	int ans = 0;
	for (int x = 0; x < height; x++)
		for (int y = 0; y < width; y++) {
			if (grid.data[x].data[y] != '#') continue;
			for (int i = 0; i < height - x; i++)
				for (int j = 1; j < width - y; j++) {
					if (square_question_mark(grid, x, y, i, j, width, height)) ans++;
				}
		}

	answer("%d", ans);
}
