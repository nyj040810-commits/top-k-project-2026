#include "topk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int checks = 0;
static int failures = 0;

static int intCmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static void checkCase(const char *name,
                      const int *input,
                      size_t n, size_t k) {
    int *data = malloc((n ? n : 1) * sizeof(int));
    int *expected = malloc((n ? n : 1) * sizeof(int));
    int *result = malloc((k ? k : 1) * sizeof(int));

    if (!data || !expected || !result) {
        fprintf(stderr, "Allocation failed\n");
        exit(1);
    }

    if (n > 0)
        memcpy(expected, input, n * sizeof(int));

    qsort(expected, n, sizeof(int), intCmp);

    for (size_t a = 0; a < ALGORITHM_COUNT; a++) {
        if (n > 0)
            memcpy(data, input, n * sizeof(int));

        TopKStats stats;
        int ok = ALGORITHMS[a].select(
            data, n, k, result, &stats
        );

        if (ok) {
            qsort(result, k, sizeof(int), intCmp);

            for (size_t i = 0; i < k; i++) {
                if (result[i] != expected[n - k + i]) {
                    ok = 0;
                    break;
                }
            }
        }

        checks++;

        if (!ok) failures++;

        printf("%-5s %-14s %s (n=%zu, k=%zu)\n",
               ok ? "PASS" : "FAIL",
               ALGORITHMS[a].name,
               name, n, k);
    }

    free(data);
    free(expected);
    free(result);
}

int main(void) {
    int mixed[] = {7, 2, 9, 4, 8, 1, 6, 3};
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int reversed[] = {8, 7, 6, 5, 4, 3, 2, 1};
    int duplicate[] = {5, 5, 2, 8, 8, 8, 3, 5};
    int equal[] = {4, 4, 4, 4, 4};
    int negative[] = {-9, -2, -7, -1, -5};
    int extreme[] = {INT_MIN, 0, INT_MAX, -1, 1};
    int single[] = {42};

    checkCase("mixed", mixed, 8, 3);
    checkCase("sorted", sorted, 8, 3);
    checkCase("reversed", reversed, 8, 3);
    checkCase("duplicates", duplicate, 8, 4);
    checkCase("all equal", equal, 5, 3);
    checkCase("negative", negative, 5, 2);
    checkCase("extreme", extreme, 5, 3);
    checkCase("single", single, 1, 1);
    checkCase("k=1", mixed, 8, 1);
    checkCase("k=n", mixed, 8, 8);
    checkCase("k=0", mixed, 8, 0);
    checkCase("empty", NULL, 0, 0);

    int randomData[1000];
    srand(2026);

    for (size_t i = 0; i < 1000; i++)
        randomData[i] = rand() % 10000 - 5000;

    checkCase("random", randomData, 1000, 10);
    checkCase("random", randomData, 1000, 100);
    checkCase("random", randomData, 1000, 500);
    checkCase("random", randomData, 1000, 1000);

    for (size_t a = 0; a < ALGORITHM_COUNT; a++) {
        TopKStats stats;
        int result[9];

        int ok = !ALGORITHMS[a].select(
            mixed, 8, 9, result, &stats
        );

        checks++;
        if (!ok) failures++;

        printf("%-5s %-14s invalid k\n",
               ok ? "PASS" : "FAIL",
               ALGORITHMS[a].name);
    }

    printf("\n%d checks, %d failures\n",
           checks, failures);

    return failures != 0;
}
