/** Shuffles: from the last place down, each number is swapped with one before it. */
#include "mixed.hpp"

void mixed_order(int *a, int n) {
    for (int i = 0; i < n; i++) {
        a[i] = i;
    }
    unsigned state = 2026;
    for (int i = n - 1; i > 0; i--) {
        state ^= state << 13;               /* xorshift: a small generator of random-looking numbers */
        state ^= state >> 17;
        state ^= state << 5;
        int j = static_cast<int>(state >> 1) % (i + 1);
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}
