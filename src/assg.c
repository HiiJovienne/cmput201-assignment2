#include "assg.h"
#include <stddef.h>

#define MAX_NODES 100

// Fixed-size storage for Milestone
static Node nodes[MAX_NODES];
static int node_count = 0;

static Node *open_storage[MAX_NODES];
static Node *closed_storage[MAX_NODES];

// Compare priorities: f, h, x, y
static bool higher_priority(const Node *a, const Node *b) {
    if (a->f != b->f)
        return a->f < b->f;

    if (a->h != b->h)
        return a->h < b->h;

    if (a->x != b->x)
        return a->x < b->x;

    return a->y < b->y;
}

// Swap two Node pointers
static void swap_nodes(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

// Create a node
Node *create_node(int x, int y, int g, int h, Node *parent) {
    if (node_count >= MAX_NODES)
        return NULL;

    Node *node = &nodes[node_count++];

    node->x = x;
    node->y = y;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->parent = parent;

    return node;
}

// Initialize the Open List
void heap_init(MinHeap *heap) {
    if (heap == NULL)
        return;

    node_count = 0;

    heap->data = open_storage;
    heap->size = 0;
    heap->capacity = MAX_NODES;
}

// Move a node up to restore heap order
void heapify_up(MinHeap *heap, int index) {
    if (heap == NULL || index < 0 || index >= heap->size)
        return;

    while (index > 0) {
        int parent = (index - 1) / 2;

        if (!higher_priority(heap->data[index],
                             heap->data[parent])) {
            break;
        }

        swap_nodes(&heap->data[index],
                   &heap->data[parent]);

        index = parent;
    }
}

// Move a node down to restore heap order
void heapify_down(MinHeap *heap, int index) {
    if (heap == NULL || index < 0 || index >= heap->size)
        return;

    while (1) {
        int best = index;

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < heap->size &&
            higher_priority(heap->data[left],
                            heap->data[best])) {
            best = left;
        }

        if (right < heap->size &&
            higher_priority(heap->data[right],
                            heap->data[best])) {
            best = right;
        }

        if (best == index)
            break;

        swap_nodes(&heap->data[index],
                   &heap->data[best]);

        index = best;
    }
}

// Insert a node into the Open List
void heap_insert(MinHeap *heap, Node *node) {
    if (heap == NULL || node == NULL ||
        heap->size >= heap->capacity) {
        return;
    }

    int index = heap->size;

    heap->data[index] = node;
    heap->size++;

    heapify_up(heap, index);
}

// Extract the highest-priority node
Node *heap_extract_min(MinHeap *heap) {
    if (heap == NULL || heap->size == 0)
        return NULL;

    Node *result = heap->data[0];

    heap->size--;

    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heapify_down(heap, 0);
    }

    return result;
}

// Find a node in the Open List
int heap_find(const MinHeap *heap, int x, int y) {
    if (heap == NULL)
        return -1;

    for (int i = 0; i < heap->size; i++) {
        if (heap->data[i]->x == x &&
            heap->data[i]->y == y) {
            return i;
        }
    }

    return -1;
}

// Decrease the cost of a node
void heap_decrease_key(MinHeap *heap,
                       int index,
                       int new_g,
                       int new_h) {
    if (heap == NULL || index < 0 ||
        index >= heap->size) {
        return;
    }

    Node *node = heap->data[index];

    node->g = new_g;
    node->h = new_h;
    node->f = new_g + new_h;

    heapify_up(heap, index);
}

// Check whether the Open List is empty
bool heap_is_empty(const MinHeap *heap) {
    return heap == NULL || heap->size == 0;
}

// Clean the Open List
void heap_free(MinHeap *heap) {
    if (heap == NULL)
        return;

    // Static storage: no free() needed
    heap->data = NULL;
    heap->size = 0;
    heap->capacity = 0;
}

// Initialize the Closed List
void closed_list_init(ClosedList *list) {
    if (list == NULL)
        return;

    list->data = closed_storage;
    list->size = 0;
    list->capacity = MAX_NODES;
}

// Add a node to the Closed List
void closed_list_add(ClosedList *list, Node *node) {
    if (list == NULL || node == NULL ||
        list->size >= list->capacity) {
        return;
    }

    list->data[list->size++] = node;
}

// Check whether a node exists in the Closed List
bool closed_list_contains(const ClosedList *list,
                          int x,
                          int y) {
    if (list == NULL)
        return false;

    for (int i = 0; i < list->size; i++) {
        if (list->data[i]->x == x &&
            list->data[i]->y == y) {
            return true;
        }
    }

    return false;
}

// Clean the Closed List
void closed_list_free(ClosedList *list) {
    if (list == NULL)
        return;

    // Static storage: no free() needed
    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}