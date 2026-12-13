#include "topk.h"

static uint32_t nextRandom(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int quickSelect(int *data, size_t n, size_t k,
                int *result, TopKStats *stats) {
    statsReset(stats);

    if (k > n) return 0;
    if (k == 0) return 1;

    size_t target = n - k;
    size_t lo = 0;
    size_t hi = n;

    uint32_t seed = 20261213u;

    while (hi - lo > 1) {
        size_t pivotIndex =
            lo + nextRandom(&seed) % (hi - lo);

        int pivot = data[pivotIndex];

        size_t lt = lo;
        size_t i = lo;
        size_t gt = hi;

        while (i < gt) {
            int cmp = compareInt(data[i], pivot, stats);

            if (cmp < 0) {
                swapInt(&data[lt], &data[i], stats);
                lt++;
                i++;
            } else if (cmp > 0) {
                gt--;
                swapInt(&data[i], &data[gt], stats);
            } else {
                i++;
            }
        }

        if (target < lt) {
            hi = lt;
        } else if (target >= gt) {
            lo = gt;
        } else {
            break;
        }
    }

    for (size_t i = 0; i < k; i++) {
        result[i] = data[n - k + i];
        stats->moves++;
    }

    return 1;
}
