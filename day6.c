#include "common.c"

typedef struct Problem {
	long inputs[8];
	int inputs_length;
	bool is_multiply;
} Problem;

void part1(char* input) {
	Problem problems[1024] = {0};
	int current_problem = 0;
	int problems_length = 0;
	while (input[0] != '+' && input[0] != '*') {
		while (input[0] == ' ') input++;

		if (input[0] == '\n') {
			input++;
			current_problem = 0;
			continue;
		}

		long n = strtol(input, &input, 10);
		problems[current_problem].inputs[problems[current_problem].inputs_length++] = n;
		current_problem++;
		problems_length = MAX(problems_length, current_problem);
	}

	current_problem = 0;
	while (current_problem < problems_length) {
		if (input[0] == ' ') {
			input++;
			continue;
		}
		if (input[0] == '*') {
			problems[current_problem].is_multiply = true;
		}
		input++;
		current_problem++;
	}

	println("problems_length = %d\nproblems = [", problems_length);
	for (int i = 0; i < problems_length; i++) {
		print("[");
		for (int j = 0; j < problems[i].inputs_length; j++) print("%ld,", problems[i].inputs[j]);
		println("], %c", problems[i].is_multiply ? '*' : '+');
	}
	println("]");

	long sum = 0;
	for (int i = 0; i < problems_length; i++) {
		Problem p = problems[i];
		if (p.is_multiply) {
			long product = 1;
			for (int j = 0; j < p.inputs_length; j++) product *= p.inputs[j];
			sum += product;
		} else {
			for (int j = 0; j < p.inputs_length; j++) sum += p.inputs[j];
		}
	}

	answer("%ld", sum);
}

void part2(char* input) {
	Problem problems[1024] = {0};
	int problems_length = 0;

	StringArray grid = array_from_lines(slice_from_cstr(input));

	for (int i = 0; i < grid.data[0].length; i++) {
		long n = 0;
		for (int j = 0; j < grid.length; j++) {
			char c = grid.data[j].data[i];
			if (isdigit(c)) n = n * 10 + c - '0';
			if (c == '*') problems[problems_length].is_multiply = true;
		}
		// HARD assumption that n is never 0; if n is intended to be 0 and is_multiply is true, this is wrong
		if (n == 0) {
			problems_length++;
			continue;
		}

		problems[problems_length].inputs[problems[problems_length].inputs_length++] = n;
	}

	problems_length++;

	println("problems_length = %d\nproblems = [", problems_length);
	for (int i = 0; i < problems_length; i++) {
		print("[");
		for (int j = 0; j < problems[i].inputs_length; j++) print("%ld,", problems[i].inputs[j]);
		println("], %c", problems[i].is_multiply ? '*' : '+');
	}
	println("]");

	long sum = 0;
	for (int i = 0; i < problems_length; i++) {
		Problem p = problems[i];
		if (p.is_multiply) {
			long product = 1;
			for (int j = 0; j < p.inputs_length; j++) product *= p.inputs[j];
			sum += product;
		} else {
			for (int j = 0; j < p.inputs_length; j++) sum += p.inputs[j];
		}
	}

	answer("%ld", sum);
}
