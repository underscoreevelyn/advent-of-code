#include "common.c"
#include <stdint.h>
#include <z3.h>

typedef uint16_t MachineState;

typedef struct MachineTransitionArray {
	MachineState* data;
	int length, capacity;
} MachineTransitionArray;

typedef struct Machine {
	MachineState target_state;
	MachineTransitionArray transitions;
	int joltage_requirement[10];
} Machine;

MachineState parse_final_state(StringSlice s) {
	println("parse_final_state(\"%.*s\");", s.length, s.data);
	assert(s.length > 2);
	assert(s.data[0] == '[');
	assert(s.data[s.length - 1] == ']');
	s.length -= 2;
	s.data++;
	MachineState target_state = 0;
	for (int i = 0; i < s.length; i++) {
		if (s.data[i] == '#') target_state = target_state | (1 << i);
	}
	return target_state;
}

MachineState parse_transition_state(StringSlice s) {
	println("parse_transition_state(\"%.*s\");", s.length, s.data);
	assert(s.length > 2);
	assert(s.data[0] == '(');
	assert(s.data[s.length - 1] == ')');

	char* cursor = s.data + 1;
	MachineState transition_state = 0;
	// bad
	while (cursor[-1] != ')') {
		// these are always a single digit!
		transition_state = transition_state | (1 << (*cursor - '0'));
		cursor += 2;
	}

	return transition_state;
}

Machine parse_machine(StringSlice line) {
	StringSlice target_state_s = split_by_delimiter(&line, ' ');
	MachineState target_state = parse_final_state(target_state_s);
	Machine m = {target_state, {0}, {0}};

	StringSlice s;
	for (s = split_by_delimiter(&line, ' '); s.length > 0; s = split_by_delimiter(&line, ' ')) {
		if (s.length <= 2) continue; // ???
		if (s.data[0] == '(') {
			MachineState state = parse_transition_state(s);
			VEC_PUSH((m.transitions), state);
		} else if (s.data[0] == '{') {
			char* cursor = s.data;
			int i = 0;
			while (*cursor != '}') {
				m.joltage_requirement[i++] = strtol(cursor + 1, &cursor, 10);
			}
			break;
		} else {
			assert("Unexpected input????" && false);
		}
	}

	return m;
}

int count_presses(int buttons) {
	return __builtin_popcount(buttons);
}

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int presses = 0;
	FOR_LINES(line, slice) {
		Machine m = parse_machine(line);
		int possibilities = 1 << m.transitions.length;
		int min_presses = INT32_MAX;
		for (int i = 0; i < possibilities; i++) {
			MachineState state = 0;
			for (int j = 0; j < m.transitions.length; j++)
				if (i & (1 << j)) state = state ^ m.transitions.data[j];
			if (state == m.target_state) min_presses = MIN(min_presses, count_presses(i));
		}
		presses += min_presses;
	}

	answer("%d", presses);
}

typedef struct AstArray {
	Z3_ast* data;
	int length, capacity;
} AstArray;

// so i attempted to do this one using dp/backtracking and it did NOT work, it was way too fucking slow
// i then tried (briefly) to write the solver myself, realized it was fucking hard, gave up and used z3
// at least i kinda understand how to write z3 now, at least, but the extra -lz3 in my makefile is very sad
void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);

	int presses = 0;
	FOR_LINES(line, slice) {
		Machine m = parse_machine(line);
		Z3_config config = Z3_mk_config();
		Z3_context context = Z3_mk_context(config);
		Z3_optimize optimize = Z3_mk_optimize(context);
		Z3_sort int_sort = Z3_mk_int_sort(context);

		AstArray variables = {0};
		for (int i = 0; i < m.transitions.length; i++) {
			Z3_symbol symbol = Z3_mk_int_symbol(context, i);
			Z3_ast variable = Z3_mk_const(context, symbol, int_sort);
			VEC_PUSH(variables, variable);
		}

		for (int i = 0; i < 12; i++) {
			AstArray to_add = {0};
			for (int j = 0; j < m.transitions.length; j++) {
				if (m.transitions.data[j] & (1 << i)) VEC_PUSH(to_add, variables.data[j]);
			}
			if (to_add.length == 0) continue;
			Z3_ast add = Z3_mk_add(context, to_add.length, to_add.data);
			Z3_ast constraint = Z3_mk_eq(context, add, Z3_mk_int(context, m.joltage_requirement[i], int_sort));
			Z3_optimize_assert(context, optimize, constraint);
		}

		Z3_ast total = Z3_mk_add(context, variables.length, variables.data);
		Z3_optimize_minimize(context, optimize, total);
		for (int i = 0; i < variables.length; i++) {
			Z3_ast gt = Z3_mk_ge(context, variables.data[i], Z3_mk_int(context, 0, int_sort));
			Z3_optimize_assert(context, optimize, gt);
		}

		int result = Z3_optimize_check(context, optimize, 0, NULL);
		if (result == Z3_L_TRUE) {
			Z3_ast output;
			bool success = Z3_model_eval(context, Z3_optimize_get_model(context, optimize), total, true, &output);
			if (success) {
				// surely this is not the only way to get this information out of the Z3_ast...
				const char* uhhhh = Z3_ast_to_string(context, output);
				println("to_string: %s", uhhhh);
				presses += strtol(uhhhh, NULL, 10);
			} else {
				eprintln("oops?");
			}
		}

		Z3_del_context(context);
	}

	answer("%d", presses);
}
