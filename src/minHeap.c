#include "topk.h"
#include <stdlib.h>

static void siftDown(int *heap, size_t root,
                     size_t n, TopKStats *stats) {
    while (1) {
        size_t smallest = root;
        size_t left = 2 * root + 1;
        size_t right = left + 1;

        if (left < n &&
            compareInt(heap[left],
                       heap[smallest], stats) < 0) {
            smallest = left;
        }

        if (right < n &&
            compareInt(heap[right],
                       heap[smallest], stats) < 0) {
            smallest = right;
        }

        if (smallest == root) break;

        swapInt(&heap[root], &heap[smallest], stats);
        root = smallest;
    }
}

int minHeap(int *data, size_t n, size_t k,
            int *result, TopKStats *stats) {
    statsReset(stats);

    if (k > n) return 0;
    if (k == 0) return 1;

    int *heap = malloc(k * sizeof(int));
    if (!heap) return 0;

    stats->extraBytes = k * sizeof(int);

    for (size_t i = 0; i < k; i++) {
        heap[i] = data[i];
        stats->moves++;
    }

    for (size_t i = k / 2; i > 0; i--) {
        siftDown(heap, i - 1, k, stats);
    }

    for (size_t i = k; i < n; i++) {
        if (compareInt(data[i], heap[0], stats) > 0) {
            heap[0] = data[i];
            stats->moves++;

            siftDown(heap, 0, k, stats);
        }
    }

    for (size_t i = 0; i < k; i++) {
        result[i] = heap[i];
        stats->moves++;
    }

    free(heap);
    return 1;
}
