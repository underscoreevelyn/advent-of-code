#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void part1(char* input);
void part2(char* input);

char* next_arg(int* argc, char*** argv) {
	if (*argc == 0) return NULL;

	*argc -= 1;
	*argv += 1;
	return (*argv)[-1];
}

static bool verbose = false;

int main(int argc, char** argv) {
	char* program = next_arg(&argc, &argv);
	char* input_path = next_arg(&argc, &argv);
	char* part = next_arg(&argc, &argv);

	if (input_path == NULL || part == NULL) {
		fprintf(stderr,
		        "Didn't understand args, usage:\n"
		        "\t%s [path to input] [part1|part2]",
		        program);
		return 1;
	}

	char* arg;
	while ((arg = next_arg(&argc, &argv))) {
		if (!strcmp(arg, "-v")) {
			verbose = true;
		}
	}

	FILE* f = fopen(input_path, "r");

	if (f == NULL) {
		fprintf(stderr, "Couldn't open %s (%s)\n", input_path, strerror(errno));
		return 1;
	}

	fseek(f, 0, SEEK_END);
	long file_size = ftell(f);
	fseek(f, 0, SEEK_SET);

	char* input_string = malloc(file_size + 1);
	fread(input_string, file_size, 1, f);
	input_string[file_size] = 0;

	if (!strcmp(part, "part1")) {
		part1(input_string);
	} else if (!strcmp(part, "part2")) {
		part2(input_string);
	} else {
		fprintf(stderr, "Didn't recognize part %s (should be either 'part1' or 'part2')\n", part);
	}

	fclose(f);
}

__attribute__((format(printf, 1, 2))) void println(const char* format, ...) {
	if (verbose) {
		va_list args;
		va_start(args, format);
		vprintf(format, args);
		printf("\n");
		va_end(args);
	}
}

__attribute__((format(printf, 1, 2))) void eprintln(const char* format, ...) {
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	fprintf(stderr, "\n");
	va_end(args);
}

__attribute__((format(printf, 1, 2))) void print(const char* format, ...) {
	if (verbose) {
		va_list args;
		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}
}

__attribute__((format(printf, 1, 2))) void eprint(const char* format, ...) {
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
}

__attribute__((format(printf, 1, 2))) void answer(const char* format, ...) {

	va_list args;
	va_start(args, format);
	printf("Answer: \n\t");
	vprintf(format, args);
	printf("\n");
	va_end(args);
}

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define VEC_PUSH(v, c)                                                                                                                                         \
	{                                                                                                                                                          \
		if (v.length >= v.capacity) {                                                                                                                          \
			if (v.capacity == 0) {                                                                                                                             \
				v.capacity = 4;                                                                                                                                \
				v.data = malloc(v.capacity * (sizeof(*v.data)));                                                                                               \
			} else {                                                                                                                                           \
				v.capacity *= 2;                                                                                                                               \
				assert((v.data = reallocarray(v.data, v.capacity, sizeof(*v.data))));                                                                          \
			}                                                                                                                                                  \
		}                                                                                                                                                      \
		v.data[v.length] = c;                                                                                                                                  \
		v.length++;                                                                                                                                            \
	}

#define VEC_CLONE(v, c)                                                                                                                                        \
	{                                                                                                                                                          \
		c.length = v.length;                                                                                                                                   \
		c.capacity = v.capacity;                                                                                                                               \
		int datasize = v.capacity * (sizeof(*v.data));                                                                                                         \
		c.data = malloc(datasize);                                                                                                                             \
		memcpy(c.data, v.data, datasize);                                                                                                                      \
	}

#define VEC_DESTROY(v) free(v.data)

typedef struct IntArray {
	int* data;
	int length;
	int capacity;
} IntArray;

typedef struct LongArray {
	long* data;
	int length;
	int capacity;
} LongArray;

typedef struct StringSlice {
	char* data;
	int length;
} StringSlice;

typedef struct StringArray {
	StringSlice* data;
	int length;
	int capacity;
} StringArray;

StringSlice slice_from_cstr(char* str) {
	return (StringSlice){
	    .data = str,
	    .length = strlen(str),
	};
}

StringSlice lines(StringSlice* str) {
	StringSlice slice = {
	    .data = str->data,
	    .length = -1,
	};

	if (str->length <= 0) {
		return slice;
	}

	int i = 0;
	while (str->data[i] != '\n' && i < str->length) {
		i++;
	}

	slice.length = i;
	str->data += i + 1;
	str->length -= i + 1;

	return slice;
}

#define FOR_LINES(l, s) for (StringSlice l = lines(&s); l.length != -1; l = lines(&s))

StringArray array_from_lines(StringSlice str) {
	StringArray array = {0};

	while (str.length > 0) {
		StringSlice slice = lines(&str);
		if (slice.length > 0) {
			VEC_PUSH(array, slice);
		}
	}

	return array;
}

StringArray array_from_double_lines(StringSlice str) {
	StringArray array = {0};

	while (str.length > 0) {
		StringSlice slice = str;
		int i = 0;
		while (i < str.length && (str.data[i] != '\n' || str.data[i + 1] != '\n')) {
			i++;
		}

		slice.length = i;
		str.data += i + 2;
		str.length -= i + 2;

		if (slice.length > 0) {
			VEC_PUSH(array, slice);
		}
	}

	return array;
}

StringSlice split_by_delimiter(StringSlice* input, char delim) {
	StringSlice slice = {
	    .data = input->data,
	    .length = -1,
	};

	if (input->length <= 0) {
		return slice;
	}

	int i = 0;
	while (input->data[i] != delim && i < input->length) {
		i++;
	}

	slice.length = i;
	input->data += i + 1;
	input->length -= i + 1;

	return slice;
}

StringArray array_from_split_delimiter(StringSlice str, char delim) {
	StringArray array = {0};

	while (str.length > 0) {
		StringSlice slice = split_by_delimiter(&str, delim);
		if (slice.length > 0) {
			VEC_PUSH(array, slice);
		}
	}

	return array;
}

bool slice_eq_cstr(StringSlice slice, const char* str) {
	if (str[slice.length] != 0) return false;

	for (int i = 0; i < slice.length; i++) {
		if (slice.data[i] != str[i]) return false;
	}

	return true;
}

bool slice_eq_slice(StringSlice a, StringSlice b) {
	if (a.length != b.length) return false;

	for (int i = 0; i < a.length; i++)
		if (a.data[i] != b.data[i]) return false;

	return true;
}

void print_slice(StringSlice slice) {
	if (verbose) {
		printf("%.*s", slice.length, slice.data);
	}
}

int parse_slice_int(StringSlice slice) {
	int ret = 0;
	bool negative = slice.length > 0 && slice.data[0] == '-';

	for (int i = negative ? 1 : 0; i < slice.length; i++) {
		if (!isdigit(slice.data[i])) return ret;
		ret = ret * 10 + slice.data[i] - 0x30;
	}
	return ret * (negative ? -1 : 1);
}

typedef struct HugeN {
	unsigned long components[8];
} HugeN;

HugeN huge_n_add(HugeN a, HugeN b) {
	HugeN answer = {0};
	int carry = 0;
	for (int i = 7; i >= 0; i--) {
		answer.components[i] = a.components[i] + b.components[i] + carry;
		carry = (a.components[i] > answer.components[i] || b.components[i] > answer.components[i]) ? 1 : 0;
	}
	return answer;
}

HugeN huge_n_from_long(long n) {
	HugeN a = {0};
	a.components[7] = n;
	return a;
}

void print_huge_n_hex(HugeN n) {
	char digits[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

	print("0x");
	for (int i = 0; i < 8; i++) {
		for (long j = 0xf000000000000000; j != 0; j >>= 4) {
			long bit = n.components[i] & j;
			while (bit != 0 && (bit & 0xf) == 0) {
				bit >>= 4;
			}
			print("%c", digits[bit]);
		}
	}
}

void print_int_array(IntArray array) {
	println("%d: [", array.length);
	for (int i = 0; i < array.length; i++) {
		println("\t%d", array.data[i]);
	}
	println("]");
}

typedef struct {
	int* data;
	int capacity;
	int start;
	int end;
} IntQueue;

IntQueue new_queue(int capacity) {
	return (IntQueue){
	    .data = malloc(sizeof(int) * capacity),
	    .capacity = capacity,
	    .start = 0,
	    .end = 0,
	};
}

void queue_insert(IntQueue* queue, int value) {
	int new_end = (queue->end + 1) % queue->capacity;
	assert(new_end != queue->start);
	queue->data[queue->end] = value;
	queue->end = new_end;
}

void queue_insert_unique(IntQueue* queue, int value) {
	for (int i = queue->start; i != queue->end; i = (i + 1) % queue->capacity) {
		if (queue->data[i] == value) return;
	}
	int new_end = (queue->end + 1) % queue->capacity;
	assert(new_end != queue->start);
	queue->data[queue->end] = value;
	queue->end = new_end;
}

int queue_pop(IntQueue* queue) {
	assert(queue->start != queue->end);
	int ret = queue->data[queue->start];
	queue->start = (queue->start + 1) % queue->capacity;
	return ret;
}
