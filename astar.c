// hey, try to remember this is here for later
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	void* data;
	size_t size;
} AStarState;

typedef struct {
	AStarState state;
	long cost;
} AStarEdge;

typedef struct StateHashSet {
	AStarState* items;
	size_t length;
	size_t capacity;
} StateHashSet;

// sdbm hash
uint32_t hash_state(AStarState state) {
	uint32_t hash = state.size;

	char* state_data = (state.size > 0) ? state.data : (&state.data);
	size_t hash_size = (state.size > 0) ? state.size : sizeof(void*);

	for (size_t i = 0; i < hash_size; i++) hash = (hash << 6) + (hash << 16) - hash + state_data[i];

	return hash;
}

bool state_equal(AStarState a, AStarState b) {
	return a.size == b.size && ((a.size == 0) ? (a.data == b.data) : (memcmp(a.data, b.data, a.size) == 0));
}

void state_set_insert(StateHashSet* set, AStarState state) {
	if (set->length >= set->capacity / 2) {
		size_t new_capacity = (set->capacity == 0) ? 128 : (set->capacity * 2);
		AStarState* new_items = calloc(new_capacity, sizeof(AStarState));
		StateHashSet new_set = {
		    .length = set->length,
		    .capacity = new_capacity,
		    .items = new_items,
		};
		for (size_t i = 0; i < set->length; i++) {
			if (set->items[i].data != NULL) state_set_insert(&new_set, set->items[i]);
		}
		free(set->items);
		*set = new_set;
	}

	size_t bucket = hash_state(state) % set->capacity;
	for (size_t i = bucket; i != (bucket + set->capacity - 1) % set->capacity; i = (i + 1) % set->capacity) {
		if (set->items[i].data == NULL || state_equal(state, set->items[i])) {
			set->items[i] = state;
			break;
		}
	}
	set->length++;
}

bool state_set_has(StateHashSet* set, AStarState state) {
	if (set->length == 0) return false;
	size_t starting_bucket = hash_state(state) % set->capacity;
	for (size_t i = starting_bucket; i != (starting_bucket + set->capacity - 1) % set->capacity; i = (i + 1) % set->capacity) {
		if (set->items[i].data == NULL) return false;
		if (state_equal(state, set->items[i])) return true;
	}

	return false;
}

void state_set_free(StateHashSet set, void (*free_item)(AStarState state, void* user_data), void* user_data) {
	for (size_t i = 0; i < set.length; i++) {
		free_item(set.items[i], user_data);
	}
	free(set.items);
}

typedef struct AStarVisitor {
	long cost;
	AStarState state;
	long heuristic;
} AStarVisitor;

typedef struct AStarHeap {
	AStarVisitor* items;
	size_t length;
	size_t capacity;
} AStarHeap;

bool astar_heap_less(AStarVisitor a, AStarVisitor b) {
	long ax = a.cost + a.heuristic;
	long bx = b.cost + b.heuristic;
	if (ax == bx) return a.heuristic < b.heuristic;
	return ax < bx;
}

AStarVisitor astar_heap_pop(AStarHeap* heap) {
	assert(heap && heap->items && heap->length > 0);
	AStarVisitor v = heap->items[0];
	heap->items[0] = heap->items[--heap->length];
	size_t i = 0;
	while (1) {
		size_t next_left = 2 * i + 1;
		size_t next_right = 2 * i + 2;
		if ((next_left >= heap->length || astar_heap_less(heap->items[i], heap->items[next_left])) &&
		    (next_right >= heap->length || astar_heap_less(heap->items[i], heap->items[next_right])))
			break;
		size_t j;
		if (i * 2 + 2 >= heap->length || astar_heap_less(heap->items[next_left], heap->items[next_right])) {
			j = i * 2 + 1;
		} else {
			j = i * 2 + 2;
		}
		AStarVisitor tmp = heap->items[i];
		heap->items[i] = heap->items[j];
		heap->items[j] = tmp;
		i = j;
	}

	return v;
}

void astar_heap_push(AStarHeap* heap, AStarVisitor v) {
	assert(heap);

	if (heap->length >= heap->capacity) {
		size_t new_capacity = (heap->length == 0) ? 4 : (heap->length * 2);
		heap->items = reallocarray(heap->items, sizeof(AStarVisitor), new_capacity);
		heap->capacity = new_capacity;
	}

	size_t i = heap->length;
	heap->items[heap->length++] = v;
	while (i > 0) {
		if (astar_heap_less(heap->items[(i - 1) / 2], heap->items[i])) break;
		AStarVisitor tmp = heap->items[i];
		heap->items[i] = heap->items[(i - 1) / 2];
		heap->items[(i - 1) / 2] = tmp;
		i = (i - 1) / 2;
	}
}

void astar_heap_free(AStarHeap heap, void (*free_state)(AStarState state, void* user_data), void* user_data) {
	for (size_t i = 0; i < heap.length; i++) {
		free_state(heap.items[i].state, user_data);
	}
	free(heap.items);
}

long astar(AStarState start, AStarState* end, size_t end_size, AStarEdge* (*next_state)(AStarState state, void* user_data), void* next_state_user_data,
           long (*heuristic)(AStarState state, void* user_data), void* heuristic_user_data, void (*free_state)(AStarState, void* user_data),
           void* free_user_data) {
	AStarHeap next_states = {0};
	StateHashSet seen_states = {0};

	astar_heap_push(&next_states, (AStarVisitor){.state = start, .cost = 0, .heuristic = 0});

	while (next_states.length > 0) {
		AStarVisitor to_visit = astar_heap_pop(&next_states);

		if (state_set_has(&seen_states, to_visit.state)) {
			free_state(to_visit.state, free_user_data);
			continue;
		}
		state_set_insert(&seen_states, to_visit.state);

		for (size_t i = 0; i < end_size; i++) {
			if (state_equal(end[i], to_visit.state)) {
				astar_heap_free(next_states, free_state, free_user_data);
				state_set_free(seen_states, free_state, free_user_data);
				return to_visit.cost;
			}
		}

		AStarEdge* out_edges = next_state(to_visit.state, next_state_user_data);
		AStarEdge* edge;
		for (edge = out_edges; edge->cost >= 0; edge++) {
			if (state_set_has(&seen_states, edge->state)) {
				free_state(edge->state, free_user_data);
				continue;
			}
			astar_heap_push(&next_states, (AStarVisitor){
			                                  .cost = edge->cost + to_visit.cost,
			                                  .state = edge->state,
			                                  .heuristic = heuristic(edge->state, heuristic_user_data),
			                              });
		}

		if (edge->cost == -1) {
			free(out_edges);
		}
	}

	astar_heap_free(next_states, free_state, free_user_data);
	state_set_free(seen_states, free_state, free_user_data);

	return -1;
}
