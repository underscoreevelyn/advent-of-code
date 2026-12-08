// -lm
#include "common.c"
#include <math.h>

typedef struct CharArray {
	char* data;
	int length, capacity;
} CharArray;

void part1(char* input) {
	StringArray lines = array_from_lines(slice_from_cstr(input));

	for (int i = 1; i <= 6; i++) split_by_delimiter(lines.data + i / 2, ' ');

	int start = strtoll(lines.data[1].data, NULL, 10);
	int length = strtoll(lines.data[2].data, NULL, 10);

	CharArray str = {0};
	for (int i = 0; i < lines.data[0].length; i++) VEC_PUSH(str, lines.data[0].data[i]);

	// ZERO chance this naive shit works for part 2
	for (int n = 0; str.length <= start + length + 1; n++) {
		for (int i = n * 2; i >= n; i--) VEC_PUSH(str, str.data[i]);
	}

	answer("%.*s", length, str.data + start - 1);
}

// i'm pretty sure the runtime of this function is O(i^1/2)
// which is kinda funny, i can't even think of another function like that
char character_at(StringSlice initial_state, long long i) {
	if (i < initial_state.length) return initial_state.data[i];
	double x = i - initial_state.length;

	double batch = floor(sqrt(2 * x + 0.25) - 0.5);
	double index = x - (batch * batch + batch) / 2;

	return character_at(initial_state, batch * 2 - index);
}

void part2(char* input) {
	StringArray lines = array_from_lines(slice_from_cstr(input));

	for (int i = 1; i <= 6; i++) split_by_delimiter(lines.data + i / 2, ' ');

	StringSlice seed = lines.data[0];
	long long start = strtoll(lines.data[1].data, NULL, 10);
	long long length = strtoll(lines.data[2].data, NULL, 10);

	CharArray ans = {0};

	for (int i = 0; i < length; i++) {
		VEC_PUSH(ans, character_at(seed, start + i - 1 + 100000000000000));
	}

	answer("%.*s", ans.length, ans.data);
}
