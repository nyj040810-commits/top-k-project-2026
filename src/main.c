#define _POSIX_C_SOURCE 200809L

#include "topk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define REPS 5

typedef enum {
    RANDOM,
    SORTED,
    REVERSED,
    FEW_UNIQUE
} InputKind;

static const char *kindName(InputKind kind) {
    switch (kind) {
        case RANDOM: return "random";
        case SORTED: return "sorted";
        case REVERSED: return "reversed";
        case FEW_UNIQUE: return "few-unique";
    }
    return "unknown";
}

static uint32_t nextRandom(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int intCmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static void makeInput(int *data, size_t n,
                      InputKind kind) {
    uint32_t seed = 20261213u;

    for (size_t i = 0; i < n; i++) {
        switch (kind) {
            case RANDOM:
                data[i] = nextRandom(&seed) % 10000000;
                break;

            case SORTED:
                data[i] = (int)i;
                break;

            case REVERSED:
                data[i] = (int)(n - i);
                break;

            case FEW_UNIQUE:
                data[i] = nextRandom(&seed) % 16;
                break;
        }
    }
}

static double nowMs(void) {
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);

    return t.tv_sec * 1000.0 +
           t.tv_nsec / 1000000.0;
}

static void benchmark(const char *scope,
                      size_t n, size_t k,
                      InputKind kind, int csv) {
    int *input = malloc(n * sizeof(int));
    int *work = malloc(n * sizeof(int));
    int *expected = malloc(n * sizeof(int));
    int *result = malloc(k * sizeof(int));

    if (!input || !work || !expected || !result) {
        fprintf(stderr, "Allocation failed\n");
        exit(1);
    }

    makeInput(input, n, kind);

    memcpy(expected, input, n * sizeof(int));
    qsort(expected, n, sizeof(int), intCmp);

    if (!csv) {
        printf("\n[%s / %s / N=%zu / K=%zu]\n",
               scope, kindName(kind), n, k);

        printf("%-14s %12s %14s %14s %12s %8s\n",
               "Algorithm", "Time(ms)", "Compares",
               "Moves", "Memory(B)", "Correct");
    }

    for (size_t a = 0; a < ALGORITHM_COUNT; a++) {
        double totalTime = 0;
        uint64_t totalCompares = 0;
        uint64_t totalMoves = 0;
        size_t memory = 0;
        int correct = 1;

        for (int rep = 0; rep < REPS; rep++) {
            memcpy(work, input, n * sizeof(int));

            TopKStats stats;

            double start = nowMs();

            int ok = ALGORITHMS[a].select(
                work, n, k, result, &stats
            );

            double end = nowMs();

            totalTime += end - start;
            totalCompares += stats.compares;
            totalMoves += stats.moves;

            if (stats.extraBytes > memory)
                memory = stats.extraBytes;

            if (!ok) {
                correct = 0;
                break;
            }

            qsort(result, k, sizeof(int), intCmp);

            for (size_t i = 0; i < k; i++) {
                if (result[i] != expected[n - k + i]) {
                    correct = 0;
                    break;
                }
            }

            if (!correct) break;
        }

        if (!correct) {
            fprintf(stderr, "Incorrect result: %s\n",
                    ALGORITHMS[a].name);
            exit(1);
        }

        double avgTime = totalTime / REPS;
        uint64_t avgCompares = totalCompares / REPS;
        uint64_t avgMoves = totalMoves / REPS;

        if (csv) {
            printf("%s,%s,%zu,%zu,%s,%.6f,"
                   "%" PRIu64 ",%" PRIu64 ",%zu,%d\n",
                   scope, kindName(kind), n, k,
                   ALGORITHMS[a].name,
                   avgTime, avgCompares,
                   avgMoves, memory, correct);
        } else {
            printf("%-14s %12.6f %14" PRIu64
                   " %14" PRIu64 " %12zu %8s\n",
                   ALGORITHMS[a].name,
                   avgTime, avgCompares,
                   avgMoves, memory,
                   correct ? "yes" : "NO");
        }
    }

    free(input);
    free(work);
    free(expected);
    free(result);
}

int main(int argc, char **argv) {
    int csv = argc > 1 &&
              strcmp(argv[1], "--csv") == 0;

    if (csv) {
        printf("scope,input,n,k,algo,millis,"
               "compares,moves,extraBytes,correct\n");
    } else {
        printf("=== Top-K Algorithm Comparison ===\n");
        printf("Repetitions: %d\n", REPS);
        printf("Input seed: 20261213\n");
    }

    /* Experiment 1: N growth */
    size_t sizes[] = {
        1000, 10000, 100000, 1000000
    };

    for (size_t i = 0; i < 4; i++)
        benchmark("growth", sizes[i], 100,
                  RANDOM, csv);

    /* Experiment 2: K growth */
    size_t ks[] = {
        1, 10, 100, 1000, 10000, 100000
    };

    for (size_t i = 0; i < 6; i++)
        benchmark("k-growth", 100000, ks[i],
                  RANDOM, csv);

    /* Experiment 3: Input shapes */
    InputKind kinds[] = {
        RANDOM, SORTED, REVERSED, FEW_UNIQUE
    };

    for (size_t i = 0; i < 4; i++)
        benchmark("input-shapes", 100000, 100,
                  kinds[i], csv);

    return 0;
}
