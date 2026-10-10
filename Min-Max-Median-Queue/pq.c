#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LOW 0
#define HIGH 1

/*Overall Heap structure
- All elements are split into 2 halves
    - Low: the smaller half (contains the median)
    - High: the larger half
- Each half keeps 2 heaps (top value)
    - Low.min-heap: global minimum
    - Low.max-heap: median
    - High.min-heap: this value moves to Low when rebalancing
    - High.max-heap: global maximum (if empty, maximum is in Low.max-heap)
*/

typedef struct {
    int value;
    int side; // LOW or HIGH
    int pos[2]; // pos[0]: index in min-heap, pos[1]: index in max-heap
} Node;

typedef struct {
    int *a; // array of node ids
    int size; // size of heap
    int isMax; // 1 = max-heap, 0 = min-heap
    int posIdx; // pos index; entry of Node.pos[] this heap updates
} Heap;

typedef struct {
    Heap byMin;
    Heap byMax;
} Half;

static Node *nodes;
static Half half[2]; // 4 heaps
static int nodeIdx = 0;

// heap functions
static int compare(Heap *h, int i, int j) {
    int vi = nodes[h->a[i]].value;
    int vj = nodes[h->a[j]].value;
    if (h->isMax) { // max-heap
        if (vi > vj) return 1;
        return 0;
    } else { // min-heap
        if (vi < vj) return 1;
        return 0;
    }
}

// swap function
static void heap_swap(Heap *h, int i, int j) {
    int temp = h->a[i];
    h->a[i] = h->a[j];
    h->a[j] = temp;

    // record the changed location information
    nodes[h->a[i]].pos[h->posIdx] = i;
    nodes[h->a[j]].pos[h->posIdx] = j;
}

static void heapify_up(Heap *h, int i) {
    // index j: (i-1)/2 => parent 
    while (i > 0 && compare(h, i, (i-1)/2)) {
        heap_swap(h, i, (i-1)/2);
        i = (i-1) / 2;
    }
}

static void heapify_down(Heap *h, int i) {
    int left, right, j; 
    while (1) {
        left = 2*i + 1;
        right = 2*i + 2;
        j = i;
        if (left < h->size && compare(h, left, j)) j = left;
        if (right < h->size && compare(h, right, j)) j = right;
        // stop condition: 
        if (j == i) break;
        heap_swap(h, i, j);
        i = j;
    }
}

// heap push
static void heap_push(Heap *h, int id) {
    int i = h->size;

    h->a[i] = id;
    nodes[id].pos[h->posIdx] = i;
    h->size++;

    heapify_up(h, i);
}

// heap remove (any position, not only the top)
static void heap_remove(Heap *h, int i) {
    int lastIdx;

    h->size--;
    lastIdx = h->size;
    if (i == lastIdx) return;

    h->a[i] = h->a[lastIdx];
    nodes[h->a[i]].pos[h->posIdx] = i;

    heapify_up(h, i);
    heapify_down(h, i);
}

static int heap_top(Heap *h) {
    return h->a[0];
}

// heap initiate
static void heap_init(Heap *h, int isMax, int posIdx, int n) {
    h->a = (int *)malloc(sizeof(int) * n);
    h->size = 0;
    h->isMax = isMax;
    h->posIdx = posIdx;
}

// half functions
static int half_size(int s) {
    return half[s].byMin.size;
}

static void half_add(int s, int id) {
    nodes[id].side = s;
    heap_push(&half[s].byMin, id);
    heap_push(&half[s].byMax, id);
}

static void half_remove(int s, int id) {
    heap_remove(&half[s].byMin, nodes[id].pos[0]);
    heap_remove(&half[s].byMax, nodes[id].pos[1]);
}

static void rebalance(void) {
    int id;
    if (half_size(LOW) > half_size(HIGH) + 1) {
        // move LOW maximum value to HIGH
        id = heap_top(&half[LOW].byMax);
        half_remove(LOW, id);
        half_add(HIGH, id);
    } else if (half_size(LOW) < half_size(HIGH)) {
        // move HIGH minimum to LOW
        id = heap_top(&half[HIGH].byMin);
        half_remove(HIGH, id);
        half_add(LOW, id);
    }
}

void insert(int element) {
    // find the position
    int id = nodeIdx++;
    nodes[id].value = element;
    // insert element
    if (half_size(LOW) == 0 || element < nodes[heap_top(&half[LOW].byMax)].value) {
        half_add(LOW, id);
    } else {
        half_add(HIGH, id);
    }
    rebalance();
}

int delete_min(void) {
    int id = heap_top(&half[LOW].byMin);
    int min_v = nodes[id].value;
    half_remove(LOW, id);
    rebalance();
    return min_v;
}

int delete_max(void) {
    int id, max_v;
    if (half_size(HIGH) > 0) {
        id = heap_top(&half[HIGH].byMax);
        max_v = nodes[id].value;
        half_remove(HIGH, id);
    } else {
        id = heap_top(&half[LOW].byMax);
        max_v = nodes[id].value;
        half_remove(LOW, id);
    }
    rebalance();
    return max_v;
}

int delete_median(void) {
    int id = heap_top(&half[LOW].byMax);
    int median = nodes[id].value;
    half_remove(LOW, id);
    rebalance();
    return median;
}

int find_min(void) {
    int min_v = nodes[heap_top(&half[LOW].byMin)].value;
    return min_v;
}

int find_max(void) {
    int max_v;
    if (half_size(HIGH) > 0) max_v = nodes[heap_top(&half[HIGH].byMax)].value;
    // one element
    else max_v = nodes[heap_top(&half[LOW].byMax)].value;
    return max_v;
}

int find_median(void) {
    int median = nodes[heap_top(&half[LOW].byMax)].value;
    return median;
}

int is_empty(void) {
    if (half[LOW].byMax.size == 0) return 1;
    return 0;
} 

int main() {
    FILE *in, *out;
    int n, val;
    char c1, c2;

    in = fopen("pq.in", "r");
    out = fopen("pq.out", "w");

    if (in == NULL || out == NULL) return 1;

    fscanf(in, "%d", &n);

    nodes = (Node *)malloc(sizeof(Node)*n);
    if (nodes == NULL) return 1;
    heap_init(&half[LOW].byMin,  0, 0, n);
    heap_init(&half[LOW].byMax,  1, 1, n);
    heap_init(&half[HIGH].byMin, 0, 0, n);
    heap_init(&half[HIGH].byMax, 1, 1, n);

    for (int i = 0; i < n; i++) {
        fscanf(in, " %c", &c1);
        if (c1 == 'I') {
            fscanf(in, "%d", &val);
            insert(val);
        } else {
            fscanf(in, " %c", &c2);
            if (c1 == 'D') {
                if (is_empty()) continue;
                if (c2 == 'M') delete_min();
                else if (c2 == 'X') delete_max();
                else if (c2 == 'E') delete_median();
            } else if (c1 == 'F') {
                if (is_empty()) {
                    fprintf(out, "NULL\n");
                    continue;
                }
                if (c2 == 'M') fprintf(out, "%d\n", find_min());
                else if (c2 == 'X') fprintf(out, "%d\n", find_max());
                else if (c2 == 'E') fprintf(out, "%d\n", find_median());
            }
        }
    }

    free(nodes);
    free(half[LOW].byMin.a);
    free(half[LOW].byMax.a);
    free(half[HIGH].byMin.a);
    free(half[HIGH].byMax.a);
    
    fclose(in);
    fclose(out);
    
    return 0;
}