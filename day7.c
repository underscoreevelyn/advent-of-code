// -lz3
#include "common.c"
#include <z3.h>
#include <z3_api.h>

typedef struct Coord {
	int x, y;
} Coord;

typedef struct Location {
	StringSlice name;
	union {
		Coord coord;
		struct {
			int x, y;
		};
	};
} Location;

#define LOCATION_SIZE 1000
int locations_length = 0;
Location locations[LOCATION_SIZE] = {0};

Location* location_by_name(StringSlice name) {
	for (int i = 0; i < locations_length; i++) {
		if (slice_eq_slice(locations[i].name, name)) return locations + i;
	}
	return NULL;
}

void parse_input(char* input) {
	StringArray lines = array_from_lines(slice_from_cstr(input));
	while (lines.length > 0) {
		bool did_something = false;
		for (int i = 0; i < lines.length; i++) {
			StringSlice line = lines.data[i];
			StringSlice name = split_by_delimiter(&line, ' ');
			StringSlice is = split_by_delimiter(&line, ' ');
			assert(slice_eq_cstr(is, "is"));
			StringSlice uh_oh = split_by_delimiter(&line, ' ');
			if (slice_eq_cstr(uh_oh, "at")) {
				StringSlice first = split_by_delimiter(&line, ',');
				assert(locations_length < LOCATION_SIZE);
				locations[locations_length++] = (Location){
				    .name = name,
				    .x = strtoll(first.data, NULL, 10),
				    .y = strtoll(line.data, NULL, 10),
				};
			} else if (slice_eq_cstr(uh_oh, "between")) {
				StringSlice first = split_by_delimiter(&line, ' ');
				StringSlice and = split_by_delimiter(&line, ' ');
				assert(slice_eq_cstr(and, "and"));

				Location* midpoint = location_by_name(name);
				Location* end1 = location_by_name(first);
				Location* end2 = location_by_name(line);
				if ((midpoint == NULL) + (end1 == NULL) + (end2 == NULL) >= 2) continue;

				int x, y;
				StringSlice to_insert;
				if (midpoint == NULL) {
					to_insert = name;
					x = (end1->x + end2->x) / 2;
					y = (end1->y + end2->y) / 2;
				} else if (end1 == NULL) {
					to_insert = first;
					x = 2 * midpoint->x - end2->x;
					y = 2 * midpoint->y - end2->y;
				} else {
					to_insert = line;
					x = 2 * midpoint->x - end1->x;
					y = 2 * midpoint->y - end1->y;
				}

				assert(locations_length < LOCATION_SIZE);
				locations[locations_length++] = (Location){
				    .name = to_insert,
				    .x = x,
				    .y = y,
				};
			} else {
				StringSlice first = split_by_delimiter(&uh_oh, ',');
				int x = strtoll(first.data, NULL, 10);
				int y = strtoll(uh_oh.data, NULL, 10);
				StringSlice from = split_by_delimiter(&line, ' ');
				assert(slice_eq_cstr(from, "from"));

				Location* first_loc = location_by_name(line);
				Location* second_loc = location_by_name(name);
				if (first_loc == NULL && second_loc == NULL) continue;

				StringSlice unknown;
				if (first_loc != NULL) {
					unknown = name;
				} else {
					unknown = line;
					first_loc = second_loc;
					x *= -1;
					y *= -1;
				}

				assert(locations_length < LOCATION_SIZE);
				locations[locations_length++] = (Location){
				    .name = unknown,
				    .x = first_loc->x + x,
				    .y = first_loc->y + y,
				};
			}
			lines.data[i--] = lines.data[--lines.length];
			did_something = true;
		}
		if (!did_something) {
			eprintln("Got %d extra unconnected locations? i think this is intentional", lines.length);
			break;
		}
	}
}

void part1(char* input) {
	parse_input(input);

	Location* shovel = location_by_name(slice_from_cstr("SHOVEL"));
	assert(shovel != NULL);
	answer("%d,%d", shovel->x, shovel->y);
}

typedef struct NamedAst {
	Z3_ast x, y;
	StringSlice name;
} NamedAst;

typedef struct AstArray {
	NamedAst* data;
	int length, capacity;
} AstArray;

NamedAst* ast_by_name(AstArray array, StringSlice name) {
	for (int i = 0; i < array.length; i++)
		if (slice_eq_slice(array.data[i].name, name)) return array.data + i;
	return NULL;
}

// 😬
void part2(char* input) {
	StringArray lines = array_from_lines(slice_from_cstr(input));

	Z3_config config = Z3_mk_config();
	Z3_context context = Z3_mk_context(config);
	Z3_solver solver = Z3_mk_solver(context);
	Z3_sort sort = Z3_mk_real_sort(context);

	StringSlice slice = {0};
	AstArray variables = {0};
	int index = 0;
	for (int i = 0; input[i] != '\0'; i++) {
		if (isupper(input[i])) {
			if (slice.data == NULL) {
				slice.data = input + i;
				slice.length = 1;
			} else {
				slice.length++;
			}
		} else {
			if (slice.data != NULL) {
				if (ast_by_name(variables, slice) == NULL) {
					Z3_symbol symbol_x = Z3_mk_int_symbol(context, index++);
					Z3_symbol symbol_y = Z3_mk_int_symbol(context, index++);
					Z3_ast x = Z3_mk_const(context, symbol_x, sort);
					Z3_ast y = Z3_mk_const(context, symbol_y, sort);
					NamedAst ast = {
					    .name = slice,
					    .x = x,
					    .y = y,
					};
					VEC_PUSH(variables, ast);
				}
				slice.data = NULL;
			}
		}
	}
	println("variables[%d]", variables.length);

	for (int i = 0; i < lines.length; i++) {
		StringSlice line = lines.data[i];

		StringSlice first = split_by_delimiter(&line, ' ');
		split_by_delimiter(&line, ' ');
		StringSlice type = split_by_delimiter(&line, ' ');

		if (slice_eq_cstr(type, "at")) {
			char* p;
			int x = strtoll(line.data, &p, 10);
			int y = strtoll(p + 1, NULL, 10);

			NamedAst* ast = ast_by_name(variables, first);
			assert(ast != NULL);

			Z3_ast constraintx = Z3_mk_eq(context, ast->x, Z3_mk_real(context, x, 1));
			Z3_ast constrainty = Z3_mk_eq(context, ast->y, Z3_mk_real(context, y, 1));

			Z3_solver_assert(context, solver, constraintx);
			Z3_solver_assert(context, solver, constrainty);
		} else if (slice_eq_cstr(type, "between")) {
			StringSlice end = split_by_delimiter(&line, ' ');
			split_by_delimiter(&line, ' ');

			NamedAst* midpoint = ast_by_name(variables, first);
			NamedAst* end1 = ast_by_name(variables, end);
			NamedAst* end2 = ast_by_name(variables, line);
			assert(midpoint != NULL && end1 != NULL && end2 != NULL);

			Z3_ast add[2] = {midpoint->x, midpoint->x};
			Z3_ast result1 = Z3_mk_add(context, 2, add);
			add[0] = end1->x;
			add[1] = end2->x;
			Z3_ast result2 = Z3_mk_add(context, 2, add);
			Z3_ast eq = Z3_mk_eq(context, result1, result2);
			Z3_solver_assert(context, solver, eq);

			add[0] = midpoint->y;
			add[1] = midpoint->y;
			result1 = Z3_mk_add(context, 2, add);
			add[0] = end1->y;
			add[1] = end2->y;
			result2 = Z3_mk_add(context, 2, add);
			eq = Z3_mk_eq(context, result1, result2);
			Z3_solver_assert(context, solver, eq);
		} else {
			char* p;
			int x = strtoll(type.data, &p, 10);
			int y = strtoll(p + 1, NULL, 10);

			split_by_delimiter(&line, ' ');

			NamedAst* right = ast_by_name(variables, first);
			NamedAst* left = ast_by_name(variables, line);
			assert(right != NULL && left != NULL);

			Z3_ast add[2] = {left->x, Z3_mk_real(context, x, 1)};
			Z3_ast result = Z3_mk_add(context, 2, add);
			Z3_ast eq = Z3_mk_eq(context, result, right->x);
			Z3_solver_assert(context, solver, eq);

			add[0] = left->y;
			add[1] = Z3_mk_real(context, y, 1);
			result = Z3_mk_add(context, 2, add);
			eq = Z3_mk_eq(context, result, right->y);
			Z3_solver_assert(context, solver, eq);
		}
	}

	NamedAst* ast = ast_by_name(variables, slice_from_cstr("X"));
	int result = Z3_solver_check(context, solver);
	if (result == Z3_L_TRUE) {
		Z3_ast output;
		Z3_model model = Z3_solver_get_model(context, solver);
		bool success = Z3_model_eval(context, model, ast->x, true, &output);
		int x, y;
		if (success) {
			x = strtoll(Z3_ast_to_string(context, output), NULL, 10);
		} else {
			eprintln("what the fuck");
			return;
		}
		success = Z3_model_eval(context, model, ast->y, true, &output);
		if (success) {
			y = strtoll(Z3_ast_to_string(context, output), NULL, 10);
		} else {
			eprintln("what the fuck");
			return;
		}

		answer("%d,%d", x, y);
	} else {
		eprintln("it's SO over. i genuinely don't know what you did to fuck it up this badly. wow");
	}
}
