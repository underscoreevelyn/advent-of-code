#include "common.c"

typedef enum OpType {
	OPTYPE_NONE = 0,
	OPTYPE_APPEND,
	OPTYPE_MULT,
	OPTYPE_DIV,
	OPTYPE_REPLACE,
	OPTYPE_OCT,
	OPTYPE_BACKSPACE,
} OpType;

typedef struct Operation {
	OpType type;
	int arg1;
	int arg2;
} Operation;

Operation ops[16] = {0};

#define skip_left()                                                                                                                                            \
	while (input[i++] != '[')                                                                                                                                  \
		if (input[i] == '\0') return starting_value

#define push_op(...)                                                                                                                                           \
	assert(opi < 16);                                                                                                                                          \
	ops[opi++] = (Operation) {                                                                                                                                 \
		__VA_ARGS__,                                                                                                                                           \
	}

int parse_ops(char* input) {
	int i = 0;
	int opi = 0;
	int starting_value = 0;
	if (input[0] == '!') {
		starting_value = strtoll(input + 1, &input, 10);
	}
	while (true) {
		skip_left();
		switch (input[i]) {
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
			if (input[i + 1] == '-') {
				push_op(OPTYPE_REPLACE, input[i], input[i + 3]);
			} else {
				push_op(OPTYPE_APPEND, input[i] - '0');
			}
			break;
		case '*':
			push_op(OPTYPE_MULT, input[i + 1] - '0');
			break;
		case '/':
			push_op(OPTYPE_DIV, input[i + 1] - '0');
			break;
		case 'o':
			push_op(OPTYPE_OCT);
			break;
		case 'b':
			push_op(OPTYPE_BACKSPACE);
			break;
		default:
			eprintln("Unexpected token %c in op definition???", input[i]);
			break;
		}
	}
	return starting_value;
}

#define REACH_MAX 10000

int reachable_numbers[REACH_MAX] = {0};
char tmp_buf[32] = {0};

void calc_reachable(int current_number, int depth) {
	if (depth == 0) return;
	if (current_number >= REACH_MAX) return;
	// i KNEW this was gonna go infinite in part 2 so i put the dp in the original solve
	// i'm so smart
	if (reachable_numbers[current_number] < depth) {
		reachable_numbers[current_number] = depth;
		for (int i = 0; i < 16; i++) {
			Operation op = ops[i];
			switch (op.type) {
			case OPTYPE_APPEND:
				calc_reachable(current_number * 10 + op.arg1, depth - 1);
				break;
			case OPTYPE_MULT:
				calc_reachable(current_number * op.arg1, depth - 1);
				break;
			case OPTYPE_DIV:
				calc_reachable(current_number / op.arg1, depth - 1);
				break;
			case OPTYPE_REPLACE:
				snprintf(tmp_buf, 31, "%d", current_number);
				println("replace %d buf: %s (replace %c with %c)", current_number, tmp_buf, op.arg1, op.arg2);
				for (int j = 0; tmp_buf[j] != '\0'; j++) {
					if (tmp_buf[j] == op.arg1) tmp_buf[j] = op.arg2;
				}
				calc_reachable(strtoll(tmp_buf, NULL, 10), depth - 1);
				break;
			case OPTYPE_OCT:
				snprintf(tmp_buf, 31, "%o", current_number);
				println("octal %d buf: %s", current_number, tmp_buf);
				calc_reachable(strtoll(tmp_buf, NULL, 10), depth - 1);
				break;
			case OPTYPE_BACKSPACE:
				calc_reachable(current_number / 10, depth - 1);
				break;
			default:
				return;
			}
		}
	}
}

void part1(char* input) {
	int starting_value = parse_ops(input);
	for (int i = 0; i < 16; i++) println("%d", ops[i].type);
	// the depth you pass refers to the depth of 0, before you press any buttons, so you have to pass one more than the search depth you want
	calc_reachable(starting_value, 4);
	int ans = 0;
	for (int i = 0; i < REACH_MAX; i++) {
		if (reachable_numbers[i] > 0) {
			println("%d: %d", i, reachable_numbers[i]);
			ans += i;
		}
	}
	answer("%d", ans);
}

void part2(char* input) {
	int starting_value = parse_ops(input);
	for (int i = 0; i < 16; i++) println("%d", ops[i].type);
	// effectively infinite
	calc_reachable(starting_value, 1000000);
	int ans = 0;
	for (int i = 0; i < REACH_MAX; i++) {
		if (reachable_numbers[i] > 0) {
			println("%d: %d", i, reachable_numbers[i]);
			ans += i;
		}
	}
	answer("%d", ans);
}
