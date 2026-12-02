#include "common.c"
#include <ctype.h>

int positions[256] = {['r'] = 0, ['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5};
char letters[] = "roygbv";

void part1(char* input) {
	int current = 0;
	int total = 0;
	int i = 0;
	while (isalpha(input[i])) {
		println("%c", input[i]);
		int next = positions[(unsigned)input[i]];
		int traveled = (next - current + 6) % 6;
		if (traveled == 0) traveled = 6;
		current = next;
		total += traveled;
		println("%d", traveled);
		i++;
	}

	answer("%d", total);
}

void part2(char* input) {
	// ok wait what's a goofy way to do this
	int counts[6] = {0};
	for (int i = 0; isalpha(input[i]); i++) counts[positions[(unsigned)input[i]]]++;
	print("[ ");
	for (int i = 0; i < 6; i++) print("%d, ", counts[i]);
	println(" ]");
	int ans = counts[0] * 6;
	counts[0] = 0;
	int current = 0;
	println("%d", ans);
	while (true) {
		for (int i = (current + 5) % 6; i != current; i = (i + 5) % 6) {
			if (counts[i] > 0) {
				ans += (i - current + 6) % 6 + counts[i] * 6 - 6;
				current = i;
				counts[current] = 0;
				goto continue_while;
			}
		}
		answer("%d", ans);
		return;

	continue_while:
		println("%d", ans);
	}
}
