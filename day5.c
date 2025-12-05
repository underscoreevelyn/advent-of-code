#include "common.c"

typedef struct Range {
	long first;
	long last;
} Range;

typedef struct RangeArray {
	Range* data;
	int length;
	int capacity;
} RangeArray;

void part1(char* input) {
	StringArray input_bits = array_from_double_lines(slice_from_cstr(input));
	RangeArray ranges = {0};

	FOR_LINES(second, input_bits.data[0]) {
		StringSlice first = split_by_delimiter(&second, '-');

		Range r = {strtol(first.data, NULL, 10), strtol(second.data, NULL, 10)};
		VEC_PUSH(ranges, r);
	}

	println("ranges = [");
	for (int i = 0; i < ranges.length; i++) {
		Range r = ranges.data[i];
		println("\t[%ld, %ld]", r.first, r.last);
	}
	println("]");

	int count = 0;

	FOR_LINES(line, input_bits.data[1]) {
		long id = strtol(line.data, NULL, 10);

		for (int i = 0; i < ranges.length; i++) {
			Range r = ranges.data[i];
			if (r.first <= id && id <= r.last) {
				count += 1;
				break;
			}
		}
	}

	answer("%d", count);
}

void part2(char* input) {
	StringArray input_bits = array_from_double_lines(slice_from_cstr(input));
	RangeArray ranges = {0};

	FOR_LINES(second, input_bits.data[0]) {
		StringSlice first = split_by_delimiter(&second, '-');

		Range r = {strtol(first.data, NULL, 10), strtol(second.data, NULL, 10)};
		VEC_PUSH(ranges, r);
	}

	// awkward stupid O(n^2) way of doing it
	// realized afterward i can sort the array and avoid searching a second time
	// oh well
	for (int i = 0; i < ranges.length; i++) {
		for (int j = 0; j < ranges.length; j++) {
			if (i == j) continue;
			Range r1 = ranges.data[i];
			Range r2 = ranges.data[j];
			if (r2.first <= r1.first && r1.first <= r2.last) {
				println("fusing [%ld, %ld] with [%ld, %ld]", r1.first, r1.last, r2.first, r2.last);
				r2.last = MAX(r1.last, r2.last);
				ranges.data[j] = r2;
				// very stupid way to remove ranges from the final count
				ranges.data[i] = (Range){-1, -2};
				break;
			} else if (r2.first <= r1.last && r1.last <= r2.last) {
				println("fusing [%ld, %ld] with [%ld, %ld]", r1.first, r1.last, r2.first, r2.last);
				r2.first = MIN(r1.first, r2.first);
				ranges.data[j] = r2;
				ranges.data[i] = (Range){-1, -2};
				break;
			}
		}
	}

	long sum = 0;
	for (int i = 0; i < ranges.length; i++) sum += ranges.data[i].last - ranges.data[i].first + 1;

	answer("%ld", sum);
}
