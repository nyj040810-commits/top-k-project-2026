#include "topk.h"

void statsReset(TopKStats *stats) {
    stats->compares = 0;
    stats->moves = 0;
    stats->extraBytes = 0;
}

int compareInt(int a, int b, TopKStats *stats) {
    stats->compares++;
    return (a > b) - (a < b);
}

void swapInt(int *a, int *b, TopKStats *stats) {
    int temp = *a;
    *a = *b;
    *b = temp;
    stats->moves += 3;
}

const TopKAlgorithm ALGORITHMS[] = {
    {"fullSort", fullSort},
    {"minHeap", minHeap},
    {"quickSelect", quickSelect}
};

const size_t ALGORITHM_COUNT =
    sizeof(ALGORITHMS) / sizeof(ALGORITHMS[0]);
