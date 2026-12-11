#include "common.c"
#include <stdlib.h>

typedef enum Op {
	ADD,
	SUBTRACT,
} Op;

typedef enum Condition {
	NONE = 0,
	LESS,
	GREATER,
} Condition;

typedef struct Instruction {
	long operand, conditional;
	Op op;
	Condition cond;
} Instruction;

typedef struct InstructionArray {
	Instruction* data;
	int length, capacity;
} InstructionArray;

Instruction parse_instruction(StringSlice line) {
	Instruction inst = {0};
	assert(slice_eq_cstr(split_by_delimiter(&line, ' '), "acc"));
	assert(slice_eq_cstr(split_by_delimiter(&line, ' '), "="));

	StringSlice first = split_by_delimiter(&line, ' ');
	StringSlice op = split_by_delimiter(&line, ' ');
	StringSlice second = split_by_delimiter(&line, ' ');

	if (op.data[0] == '+') {
		inst.op = ADD;
		inst.operand = strtoll(second.data, NULL, 10);
	} else if (op.data[0] == '-') {
		inst.op = SUBTRACT;
		inst.operand = strtoll(first.data, NULL, 10);
	} else {
		eprintln("i don't know what this operator is? %.*s", op.length, op.data);
		abort();
	}

	if (line.length > 0) {
		assert(slice_eq_cstr(split_by_delimiter(&line, ' '), "if"));
		assert(slice_eq_cstr(split_by_delimiter(&line, ' '), "acc"));

		StringSlice cond = split_by_delimiter(&line, ' ');
		if (cond.data[0] == '>') {
			inst.cond = GREATER;
			inst.conditional = strtoll(line.data, NULL, 10);
		} else if (cond.data[0] == '<') {
			inst.cond = LESS;
			inst.conditional = strtoll(line.data, NULL, 10);
		} else {
			eprintln("i don't know what this conditional is? %.*s", cond.length, cond.data);
		}
	}

	return inst;
}

InstructionArray parse_input(char* input) {
	InstructionArray r = {0};
	StringSlice slice = slice_from_cstr(input);
	FOR_LINES(line, slice) {
		// if (slice.length == 0) continue;
		Instruction i = parse_instruction(line);
		VEC_PUSH(r, i);
	}
	return r;
}

bool compare(Instruction inst, long acc) {
	if (inst.cond == GREATER) return acc > inst.conditional;
	if (inst.cond == LESS) return acc < inst.conditional;
	return true;
}

long run_instructions(InstructionArray instructions, long accumulator) {
	for (int i = 0; i < instructions.length; i++) {
		Instruction inst = instructions.data[i];
		if (!compare(inst, accumulator)) continue;

		switch (inst.op) {
		case ADD:
			accumulator += inst.operand;
			break;
		case SUBTRACT:
			accumulator = inst.operand - accumulator;
			break;
		}
	}

	return accumulator;
}

// inclusive
typedef struct Range {
	long lower, upper;
} Range;

typedef struct RangeArray {
	Range* data;
	int length, capacity;
} RangeArray;

// jesus man
RangeArray run_instructions_reversed(InstructionArray instructions, long acc) {
	RangeArray cur = {0};
	RangeArray next = {0};
	Range start = {acc, acc};
	VEC_PUSH(cur, start);

	for (int i = instructions.length - 1; i >= 0; i--) {
		Instruction inst = instructions.data[i];

		print("[");
		for (int i = 0; i < cur.length; i++) print("[%ld, %ld], ", cur.data[i].lower, cur.data[i].upper);
		println("]");

		for (int j = 0; j < cur.length; j++) {
			Range original = cur.data[j];
			Range new = {original.lower - inst.operand, original.upper - inst.operand};
			if (inst.op == SUBTRACT) {
				long tmp = new.lower;
				new.lower = -new.upper;
				new.upper = -tmp;
			}
			println("\n\toriginal: [%ld, %ld]\n\tnew: [%ld, %ld]", original.lower, original.upper, new.lower, new.upper);

			// filter the two ranges based on the condition
			// original gets passed through if the condition is NOT satisfied
			// new gets passed through if it is.
			if (inst.cond == GREATER) {
				new.lower = MAX(new.lower, inst.conditional + 1);
				original.upper = MIN(original.upper, inst.conditional);
			} else if (inst.cond == LESS) {
				new.upper = MIN(new.upper, inst.conditional - 1);
				original.lower = MAX(original.lower, inst.conditional);
			} else {
				original.lower = original.upper + 1;
			}

			if (new.lower <= new.upper) {
				println("\tplacing new: [%ld, %ld]", new.lower, new.upper);
				VEC_PUSH(next, new);
			}
			if (original.lower <= original.upper) {
				println("\tplacing original: [%ld, %ld]", original.lower, original.upper);
				VEC_PUSH(next, original);
			}
		}

		println("\n\tmerging (%d)", next.length);
		cur.length = 0;
		for (int i = 0; i < next.length; i++) {
			Range insert = next.data[i];
			for (int j = 0; j < cur.length; j++) {
				Range r = cur.data[j];
				if (insert.upper >= r.lower - 1 && insert.lower <= r.upper + 1) {
					cur.data[j] = (Range){MIN(insert.lower, r.lower), MAX(insert.upper, r.upper)};
					goto skip_insert;
				}
			}
			VEC_PUSH(cur, insert);
		skip_insert:
			(void)0;
		}
		next.length = 0;
	}

	return cur;
}

void part1(char* input) {
	InstructionArray instructions = parse_input(input);
	answer("%ld", run_instructions(instructions, 2026));
}

void part2(char* input) {
	InstructionArray instructions = parse_input(input);
	RangeArray possibilities = run_instructions_reversed(instructions, 2026);
	print("[");
	for (int i = 0; i < possibilities.length; i++) print("[%ld, %ld], ", possibilities.data[i].lower, possibilities.data[i].upper);
	println("]");

	long ans = 0;
	for (int i = 0; i < possibilities.length; i++) ans += possibilities.data[i].upper - possibilities.data[i].lower + 1;
	answer("%ld", ans);
}
