#include <stdio.h>
#include <string.h>
#include "assg.h"

int main(void) {
    MinHeap open;
    ClosedList closed;

    heap_init(&open);
    closed_list_init(&closed);

    char line[256];
    int x, y, g, h, new_g;

    // Phase 1: Read nodes for the Open List
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strstr(line, "[O] Insert:") != NULL)
            break;
    }

    // Insert the initial nodes
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strncmp(line, "done", 4) == 0)
            break;

        if (sscanf(line, " %d , %d , %d , %d",
                   &x, &y, &g, &h) == 4) {

            Node *node = create_node(x, y, g, h, NULL);
            heap_insert(&open, node);
        }
    }

    // Phase 2: Process commands
    while (fgets(line, sizeof(line), stdin) != NULL) {

        if (strncmp(line, "Commands:", 9) == 0 ||
            line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        // Extract from Open List
        if (strncmp(line, "[O] Extract", 11) == 0) {

            Node *node = heap_extract_min(&open);

            if (node != NULL) {
                closed_list_add(&closed, node);

                printf(
                    "Extracted Node (%d, %d), f = %d, g = %d, h = %d\n",
                    node->x, node->y,
                    node->f, node->g, node->h
                );
            }

        // Find a node in Open List
        } else if (sscanf(line, "[O] Find (%d , %d)",
                          &x, &y) == 2) {

            printf("Node (%d, %d) has %sbeen found\n",
                   x, y,
                   heap_find(&open, x, y) >= 0 ? "" : "not ");

        // Find a node in Closed List
        } else if (sscanf(line, "[C] Find (%d , %d)",
                          &x, &y) == 2) {

            printf("Node (%d, %d) has %sbeen found\n",
                   x, y,
                   closed_list_contains(&closed, x, y)
                       ? "" : "not ");

        // Check whether Open List is empty
        } else if (strncmp(line, "[O] IsEmpty", 11) == 0) {

            puts(heap_is_empty(&open) ? "True" : "False");

        // Check whether Closed List is empty
        } else if (strncmp(line, "[C] IsEmpty", 11) == 0) {

            puts(closed.size == 0 ? "True" : "False");

        // Decrease Key
        } else if (sscanf(
                       line,
                       "[O] DecreaseKey (%d , %d), new_g = %d",
                       &x, &y, &new_g) == 3) {

            int index = heap_find(&open, x, y);

            if (index >= 0) {
                int old_h = open.data[index]->h;

                heap_decrease_key(
                    &open, index, new_g, old_h
                );

                printf(
                    "Decreased key for Node (%d, %d): f = %d, g = %d, h = %d\n",
                    x, y,
                    new_g + old_h, new_g, old_h
                );
            }
        }
    }

    heap_free(&open);
    closed_list_free(&closed);

    return 0;
}