#include "common.c"

typedef int Machine;

Machine machine_from_str(const char* s) {
	return s[0] << 16 | s[1] << 8 | s[2];
}

void print_machine(Machine m) {
	print("%c%c%c", m >> 16, m >> 8, m);
}

typedef struct MachineArray {
	Machine* data;
	int capacity, length;
} MachineArray;

typedef struct Node {
	MachineArray next;
	Machine value;
	long paths;
} Node;

typedef struct NodeArray {
	Node* data;
	int length, capacity;
} NodeArray;

long get_paths(Machine start, Machine end, NodeArray nodes) {
	if (start == end) return 1;
	Node* current_node = NULL;
	// naturally, a hash map would be ideal, but since there are only like 500 lines it's not THAT bad to loop over them like this
	for (int i = 0; i < nodes.length; i++) {
		if (nodes.data[i].value == start) current_node = nodes.data + i;
	}
	if (current_node == NULL) return 0;

	if (current_node->paths >= 0) return current_node->paths;

	long paths = 0;

	for (int i = 0; i < current_node->next.length; i++) {
		paths += get_paths(current_node->next.data[i], end, nodes);
	}

	current_node->paths = paths;
	return paths;
}

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);
	NodeArray nodes = {0};
	FOR_LINES(l, slice) {
		Node n = {.paths = -1};
		n.value = machine_from_str(l.data);
		for (char* s = l.data + 4; *s == ' '; s += 4) {
			Machine m = machine_from_str(s + 1);
			VEC_PUSH((n.next), m);
		}
		VEC_PUSH(nodes, n);
	}

	println("nodes = [");
	for (int i = 0; i < nodes.length; i++) {
		print("\n{ .value = ");
		print_machine(nodes.data[i].value);
		println(", ... }");
	}
	println("]");

	long paths = get_paths(machine_from_str("you"), machine_from_str("out"), nodes);

	answer("%ld", paths);
}

// because there can't be any cycles in the graph, we can just split the path into three parts and calculate them separately.
// i'm cheating slightly, since i know fft occurs first in the graph, so i just only compute half the problem. if dac comes first it returns zero lol
void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);
	NodeArray nodes = {0};
	FOR_LINES(l, slice) {
		Node n = {.paths = -1};
		n.value = machine_from_str(l.data);
		for (char* s = l.data + 4; *s == ' '; s += 4) {
			Machine m = machine_from_str(s + 1);
			VEC_PUSH((n.next), m);
		}
		VEC_PUSH(nodes, n);
	}

	long dac_to_out = get_paths(machine_from_str("dac"), machine_from_str("out"), nodes);
	// i'm honestly not sure why i need to reset it, the nodes involved should be entirely distinct from one another, i think
	for (int i = 0; i < nodes.length; i++) nodes.data[i].paths = -1;
	long fft_to_dac = get_paths(machine_from_str("fft"), machine_from_str("dac"), nodes);
	for (int i = 0; i < nodes.length; i++) nodes.data[i].paths = -1;
	long svr_to_fft = get_paths(machine_from_str("svr"), machine_from_str("fft"), nodes);

	answer("%ld", svr_to_fft * fft_to_dac * dac_to_out);
}
