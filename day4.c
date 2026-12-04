#include "common.c"

int min_instructions(StringSlice barcode) {
	// listen it's FINE. this stack frame can be a megabyte. it's NORMAL and FINE
	char pattern[1 << 20] = {0};
	for (int pattern_length = 1; pattern_length < barcode.length; pattern_length++) {
		memcpy(pattern, barcode.data, barcode.length);
		for (int offset = pattern_length; offset <= barcode.length; offset += pattern_length) {
			for (int i = 0; i < pattern_length; i++) {
				if (offset + i >= barcode.length) return pattern_length;

				if (pattern[i] != barcode.data[offset + i]) {
					if (barcode.data[offset + i] == '?') continue;
					if (pattern[i] == '?') pattern[i] = barcode.data[offset + i];
					else goto break_2;
				}
			}
		}
	break_2:
		(void)0;
	}

	return barcode.length;
}

void part1(char* input) {
	StringSlice str = slice_from_cstr(input);
	int ans = 0;
	FOR_LINES(line, str) {
		int m = min_instructions(line);
		println("%.*s: %d", line.length, line.data, m);
		ans += m;
	}
	answer("%d", ans);
}

void part2(char* input) {
	char newlines_removed[1 << 20] = {0};
	int p = 0;
	for (int i = 0; input[i] != '\0'; i++) {
		switch (input[i]) {
		case '?':
		case 'r':
		case 'o':
		case 'y':
		case 'g':
		case 'b':
		case 'v':
			newlines_removed[p++] = input[i];
		default:
			break;
		}
	}

	answer("%d", min_instructions(slice_from_cstr(newlines_removed)));
}
