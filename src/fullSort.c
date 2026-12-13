#include "topk.h"
#include <stdlib.h>

static void merge(int *a, int *aux,
                  size_t lo, size_t mid, size_t hi,
                  TopKStats *stats) {
    size_t i = lo, j = mid, p = lo;

    while (i < mid && j < hi) {
        if (compareInt(a[i], a[j], stats) <= 0)
            aux[p++] = a[i++];
        else
            aux[p++] = a[j++];

        stats->moves++;
    }

    while (i < mid) {
        aux[p++] = a[i++];
        stats->moves++;
    }

    while (j < hi) {
        aux[p++] = a[j++];
        stats->moves++;
    }

    for (p = lo; p < hi; p++) {
        a[p] = aux[p];
        stats->moves++;
    }
}

static void mergeSort(int *a, int *aux,
                      size_t lo, size_t hi,
                      TopKStats *stats) {
    if (hi - lo <= 1) return;

    size_t mid = lo + (hi - lo) / 2;

    mergeSort(a, aux, lo, mid, stats);
    mergeSort(a, aux, mid, hi, stats);

    if (compareInt(a[mid - 1], a[mid], stats) <= 0)
        return;

    merge(a, aux, lo, mid, hi, stats);
}

int fullSort(int *data, size_t n, size_t k,
             int *result, TopKStats *stats) {
    statsReset(stats);

    if (k > n) return 0;
    if (k == 0) return 1;

    int *aux = malloc(n * sizeof(int));
    if (!aux) return 0;

    stats->extraBytes = n * sizeof(int);

    mergeSort(data, aux, 0, n, stats);

    for (size_t i = 0; i < k; i++) {
        result[i] = data[n - k + i];
        stats->moves++;
    }

    free(aux);
    return 1;
}
