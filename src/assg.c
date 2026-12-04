#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "assg.h"

// Compare node priorities:
// 1. Lower f
// 2. Lower h
// 3. Smaller x
// 4. Smaller y
static bool has_higher_priority(const Node *a, const Node *b) {
    if (a->f != b->f) return a->f < b->f;
    if (a->h != b->h) return a->h < b->h;
    if (a->x != b->x) return a->x < b->x;
    return a->y < b->y;
}

static void swap_nodes(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

// Node Constructor
// Standard A*: f = g + h (Weighted A* overrides f in main.c)
Node* create_node(int x, int y, int g, int h, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) return NULL;

    node->x = x;
    node->y = y;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->parent = parent;

    return node;
}

// MinHeap (Open List) Functions
void heap_init(MinHeap *heap) {
    if (!heap) return;

    heap->capacity = 256;
    heap->size = 0;
    heap->data = malloc(sizeof(Node *) * heap->capacity);
}

void heapify_up(MinHeap *heap, int index) {
    if (!heap || index <= 0 || index >= heap->size) return;

    while (index > 0) {
        int parent = (index - 1) / 2;

        if (has_higher_priority(heap->data[index],
                                heap->data[parent])) {
            swap_nodes(&heap->data[index], &heap->data[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void heapify_down(MinHeap *heap, int index) {
    if (!heap || index < 0 || index >= heap->size) return;

    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < heap->size &&
            has_higher_priority(heap->data[left],
                                heap->data[smallest])) {
            smallest = left;
        }

        if (right < heap->size &&
            has_higher_priority(heap->data[right],
                                heap->data[smallest])) {
            smallest = right;
        }

        if (smallest != index) {
            swap_nodes(&heap->data[index],
                       &heap->data[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

void heap_insert(MinHeap *heap, Node *node) {
    if (!heap || !node) return;

    if (heap->size >= heap->capacity) {
        int new_capacity = heap->capacity * 2;

        Node **new_data = realloc(
            heap->data,
            sizeof(Node *) * new_capacity
        );

        if (!new_data) return;

        heap->data = new_data;
        heap->capacity = new_capacity;
    }

    heap->data[heap->size] = node;
    heap->size++;

    heapify_up(heap, heap->size - 1);
}

Node* heap_extract_min(MinHeap *heap) {
    if (!heap || heap->size == 0) return NULL;

    Node *min_node = heap->data[0];
    heap->size--;

    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heapify_down(heap, 0);
    }

    return min_node;
}

int heap_find(const MinHeap *heap, int x, int y) {
    if (!heap) return -1;

    for (int i = 0; i < heap->size; i++) {
        if (heap->data[i]->x == x &&
            heap->data[i]->y == y) {
            return i;
        }
    }

    return -1;
}

// Update the node cost using standard A*
void heap_decrease_key(MinHeap *heap,
                       int index,
                       int new_g,
                       int new_h) {
    if (!heap || index < 0 || index >= heap->size) return;

    heap->data[index]->g = new_g;
    heap->data[index]->h = new_h;
    heap->data[index]->f = new_g + new_h;

    heapify_up(heap, index);
    heapify_down(heap, index);
}

bool heap_is_empty(const MinHeap *heap) {
    return (!heap || heap->size == 0);
}

void heap_free(MinHeap *heap) {
    if (!heap) return;

    if (heap->data) {
        for (int i = 0; i < heap->size; i++) {
            free(heap->data[i]);
        }

        free(heap->data);
    }

    heap->data = NULL;
    heap->size = 0;
    heap->capacity = 0;
}

// Closed List Functions
void closed_list_init(ClosedList *list) {
    if (!list) return;

    list->capacity = 256;
    list->size = 0;
    list->data = malloc(sizeof(Node *) * list->capacity);
}

void closed_list_add(ClosedList *list, Node *node) {
    if (!list || !node) return;

    if (list->size >= list->capacity) {
        int new_capacity = list->capacity * 2;

        Node **new_data = realloc(
            list->data,
            sizeof(Node *) * new_capacity
        );

        if (!new_data) return;

        list->data = new_data;
        list->capacity = new_capacity;
    }

    list->data[list->size++] = node;
}

bool closed_list_contains(const ClosedList *list,
                          int x,
                          int y) {
    if (!list) return false;

    for (int i = 0; i < list->size; i++) {
        if (list->data[i]->x == x &&
            list->data[i]->y == y) {
            return true;
        }
    }

    return false;
}

void closed_list_free(ClosedList *list) {
    if (!list) return;

    if (list->data) {
        for (int i = 0; i < list->size; i++) {
            free(list->data[i]);
        }

        free(list->data);
    }

    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}

typedef struct {
    int x, y, w, h;
} Wall;

// 删除用户输入末尾的换行符
static void trim_line_endings(char *str) {
    size_t len = strlen(str);
    while (len > 0 &&
           (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

// 计算一个节点到终点的曼哈顿距离
static long long manhattan_dist(long long x1, long long y1, long long x2, long long y2) {
    long long dx = (x1 > x2) ? (x1 - x2) : (x2 - x1);
    long long dy = (y1 > y2) ? (y1 - y2) : (y2 - y1);
    return dx + dy;
}

// 计算地形权重 w = floor(5 - 4 * (h / H_max))
// 使用整数除法避免浮点数精度误差，且 1 <= w <= 5
static int compute_weight(int h, long long h_max) {
    if (h_max <= 0) return 5;
    int w = 5 - (int)((4LL * h + h_max - 1) / h_max);
    if (w < 1) return 1;
    if (w > 5) return 5;
    return w;
}

// 从终点沿着 parent 回溯并打印完整路线
static void print_final_path(Node *goal_node) {
    int path_cap = 256;
    int path_len = 0;

    Node **path = malloc(sizeof(Node *) * path_cap);
    if (!path) return;

    Node *curr = goal_node;

    while (curr != NULL) {
        if (path_len >= path_cap) {
            int new_cap = path_cap * 2;
            Node **new_path = realloc(path, sizeof(Node *) * new_cap);
            if (!new_path) {
                free(path);
                return;
            }
            path = new_path;
            path_cap = new_cap;
        }

        path[path_len++] = curr;
        curr = curr->parent;
    }

    printf("Path:\n");
    for (int i = path_len - 1; i >= 0; i--) {
        printf("(%d, %d)", path[i]->x, path[i]->y);
        if (i > 0) printf(" ");
    }
    printf("\n");
    free(path);
}

int main(void) {
    char line[256];
    int start_x = 0, start_y = 0;
    int end_x = 0, end_y = 0;

    // 1. Read Start
    printf("Start:\n");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) != NULL) {
        sscanf(line, "(%d, %d)", &start_x, &start_y);
    }

    // 2. Read End
    printf("End:\n");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) != NULL) {
        sscanf(line, "(%d, %d)", &end_x, &end_y);
    }

    // 3. Read Walls 保存墙的信息，确定地图边界
    printf("Walls:\n");
    fflush(stdout);

    int wall_count = 0;
    int wall_cap = 16;
    Wall *walls = malloc(sizeof(Wall) * wall_cap);
    if (!walls) return 1;

    long long min_x = (start_x < end_x) ? start_x : end_x;
    long long max_x = (start_x > end_x) ? start_x : end_x;
    long long min_y = (start_y < end_y) ? start_y : end_y;
    long long max_y = (start_y > end_y) ? start_y : end_y;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_line_endings(line);
        if (strcmp(line, "done") == 0) {
            break;
        }

        int wx, wy, ww, wh;
        if (sscanf(line, "(%d, %d), %d, %d", &wx, &wy, &ww, &wh) == 4) {
            if (wall_count >= wall_cap) {
                int new_cap = wall_cap * 2;
                Wall *new_walls = realloc(walls, sizeof(Wall) * new_cap);
                if (!new_walls) {
                    free(walls);
                    return 1;
                }
                walls = new_walls;
                wall_cap = new_cap;
            }

            walls[wall_count++] = (Wall){wx, wy, ww, wh};

            if (wx < min_x) min_x = wx;
            if (wy < min_y) min_y = wy;

            long long wall_max_x = (long long)wx + ww - 1;
            long long wall_max_y = (long long)wy + wh - 1;

            if (wall_max_x > max_x) max_x = wall_max_x;
            if (wall_max_y > max_y) max_y = wall_max_y;
        }
    }

    // Calculate grid size and print SW Corner
    int width = (int)(max_x - min_x + 1);
    int height = (int)(max_y - min_y + 1);

    printf("SW Corner:\n");
    printf("(%d, %d), %d, %d\n", (int)min_x, (int)min_y, width, height);

    // 计算四个外角到目标节点的最大曼哈顿距离 H_max
    long long h_sw = manhattan_dist(min_x, min_y, end_x, end_y);
    long long h_se = manhattan_dist(max_x, min_y, end_x, end_y);
    long long h_nw = manhattan_dist(min_x, max_y, end_x, end_y);
    long long h_ne = manhattan_dist(max_x, max_y, end_x, end_y);

    long long h_max = h_sw;
    if (h_se > h_max) h_max = h_se;
    if (h_nw > h_max) h_max = h_nw;
    if (h_ne > h_max) h_max = h_ne;

    // Create the wall grid 把墙转换成不能进入的格子
    bool *is_wall = calloc((size_t)width * height, sizeof(bool));
    if (!is_wall) {
        free(walls);
        return 1;
    }

    for (int i = 0; i < wall_count; i++) {
        for (int dy = 0; dy < walls[i].h; dy++) {
            for (int dx = 0; dx < walls[i].w; dx++) {
                int gx = (int)((long long)walls[i].x + dx - min_x);
                int gy = (int)((long long)walls[i].y + dy - min_y);
                is_wall[(size_t)gy * width + gx] = true;
            }
        }
    }
    free(walls);

    // 4. Initialize and start Weighted A* search
    printf("Start Search:\n");

    MinHeap open_list;
    ClosedList closed_list;

    heap_init(&open_list);
    closed_list_init(&closed_list);

    int start_gx = (int)((long long)start_x - min_x);
    int start_gy = (int)((long long)start_y - min_y);

    int end_gx = (int)((long long)end_x - min_x);
    int end_gy = (int)((long long)end_y - min_y);

    if (!is_wall[(size_t)start_gy * width + start_gx] &&
        !is_wall[(size_t)end_gy * width + end_gx]) {

        int h_start = (int)manhattan_dist(start_x, start_y, end_x, end_y);
        int w_start = compute_weight(h_start, h_max);

        Node *start_node = create_node(start_x, start_y, 0, h_start, NULL);
        if (start_node != NULL) {
            start_node->f = 0 + w_start * h_start;
            heap_insert(&open_list, start_node);
        }
    }

    // Required order: Left, Right, Top, Bottom
    const int dx_dir[4] = {-1, 1, 0, 0};
    const int dy_dir[4] = {0, 0, 1, -1};

    Node *goal_node = NULL;

    // 不断选择最佳节点，检查四周，直到成功或失败
    while (!heap_is_empty(&open_list)) {
        Node *current = heap_extract_min(&open_list);
        closed_list_add(&closed_list, current);

        // Print the newly added Closed List node
        printf("(%d, %d)\n", current->x, current->y);

        // Check whether the goal is reached
        if (current->x == end_x && current->y == end_y) {
            printf("G\n");
            goal_node = current;
            break;
        }

        // Explore neighbors
        for (int dir = 0; dir < 4; dir++) {
            long long nx = (long long)current->x + dx_dir[dir];
            long long ny = (long long)current->y + dy_dir[dir];

            if (nx < min_x || nx > max_x ||
                ny < min_y || ny > max_y) {
                continue;
            }

            int ngx = (int)(nx - min_x);
            int ngy = (int)(ny - min_y);

            if (is_wall[(size_t)ngy * width + ngx]) {
                continue;
            }

            if (closed_list_contains(&closed_list, (int)nx, (int)ny)) {
                continue;
            }

            int tentative_g = current->g + 1;
            int open_idx = heap_find(&open_list, (int)nx, (int)ny);

            if (open_idx == -1) {
                int h = (int)manhattan_dist((int)nx, (int)ny, end_x, end_y);
                int w = compute_weight(h, h_max);

                Node *neighbor = create_node((int)nx, (int)ny, tentative_g, h, current);
                if (neighbor != NULL) {
                    neighbor->f = tentative_g + w * h;
                    heap_insert(&open_list, neighbor);
                }
            } else if (tentative_g < open_list.data[open_idx]->g) {
                open_list.data[open_idx]->parent = current;

                int h = open_list.data[open_idx]->h;
                int w = compute_weight(h, h_max);

                heap_decrease_key(&open_list, open_idx, tentative_g, h);

                // 重新用加权公式更新 f 并恢复堆序
                int updated_idx = heap_find(&open_list, (int)nx, (int)ny);
                if (updated_idx != -1) {
                    open_list.data[updated_idx]->f = tentative_g + w * h;
                    heapify_up(&open_list, updated_idx);
                    heapify_down(&open_list, updated_idx);
                }
            }
        }

        if (heap_is_empty(&open_list)) {
            printf("F\n");
        } else {
            printf("P\n");
        }
    }

    if (goal_node == NULL && closed_list.size == 0) {
        printf("F\n");
    }

    // 5. Print final path 打印最终路线，释放申请的内存
    if (goal_node != NULL) {
        print_final_path(goal_node);
    }

    // Free all dynamically allocated memory
    free(is_wall);
    heap_free(&open_list);
    closed_list_free(&closed_list);

    return 0;
}
