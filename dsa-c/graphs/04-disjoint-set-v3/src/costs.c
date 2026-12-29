/** Sums up costs the demo has measured. */
#include "costs.h"

#include <stdio.h>

void print_costs(const char *what, const long *costs, int n, const char *unit) {
    long best = costs[0];
    long worst = costs[0];
    long total = 0;
    for (int i = 0; i < n; i++) {
        if (costs[i] < best) {
            best = costs[i];
        }
        if (costs[i] > worst) {
            worst = costs[i];
        }
        total += costs[i];
    }
    printf("  %s: best %ld, average %.1f, worst %ld %s\n", what, best, (double) total / n, worst, unit);
}
