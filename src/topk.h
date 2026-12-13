#ifndef TOPK_H
#define TOPK_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t compares;
    uint64_t moves;
    size_t extraBytes;
} TopKStats;

typedef int (*TopKFunction)(
    int *data,
    size_t n,
    size_t k,
    int *result,
    TopKStats *stats
);

typedef struct {
    const char *name;
    TopKFunction select;
} TopKAlgorithm;

int fullSort(int *data, size_t n, size_t k,
             int *result, TopKStats *stats);

int minHeap(int *data, size_t n, size_t k,
            int *result, TopKStats *stats);

int quickSelect(int *data, size_t n, size_t k,
                int *result, TopKStats *stats);

void statsReset(TopKStats *stats);

int compareInt(int a, int b, TopKStats *stats);

void swapInt(int *a, int *b, TopKStats *stats);

extern const TopKAlgorithm ALGORITHMS[];
extern const size_t ALGORITHM_COUNT;

#endif
