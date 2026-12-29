/** Sorting the endings of a text, and searching in them. */
#include "suffix_array.h"

#include <stdlib.h>
#include <string.h>

/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
Status create(SuffixArray *endings, const char *text) {
    int n = (int) strlen(text);
    int *from = malloc(((size_t) n + 1) * sizeof *from);
    int *to = malloc(((size_t) n + 1) * sizeof *to);
    endings->text = text;
    endings->size = 0;
    endings->starts = NULL;
    if (from == NULL || to == NULL) {
        free(from);
        free(to);
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < n; i++) {
        from[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = left + width < n ? left + width : n;
            int right = left + 2 * width < n ? left + 2 * width : n;
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                int take_left = b == right || (a < middle && strcmp(text + from[a], text + from[b]) < 0);
                to[i] = take_left ? from[a++] : from[b++];
            }
        }
        int *other = from;
        from = to;
        to = other;
    }
    free(to);
    endings->size = n;
    endings->starts = from;
    return STATUS_OK;
}

void destroy(SuffixArray *endings) {
    free(endings->starts);
    endings->starts = NULL;
    endings->size = 0;
}

/** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
static int first_from(const SuffixArray *endings, const char *phrase, int after) {
    int low = 0, high = endings->size;
    size_t m = strlen(phrase);
    while (low < high) {
        int middle = (low + high) / 2;
        int order = strncmp(endings->text + endings->starts[middle], phrase, m);
        if (order < 0 || (after && order == 0)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

int first_with(const SuffixArray *endings, const char *phrase) {
    return first_from(endings, phrase, 0);
}

/** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
int count_phrase(const SuffixArray *endings, const char *phrase) {
    return first_from(endings, phrase, 1) - first_from(endings, phrase, 0);
}

/** Two endings that share a phrase are neighbours, so it is enough to compare each ending with the next one. */
int longest_repeated(const SuffixArray *endings, int *place) {
    int longest = 0;
    *place = 0;
    for (int rank = 1; rank < endings->size; rank++) {
        const char *one = endings->text + endings->starts[rank - 1], *other = endings->text + endings->starts[rank];
        int same = 0;
        while (one[same] != '\0' && one[same] == other[same]) {
            same++;
        }
        if (same > longest) {
            longest = same;
            *place = endings->starts[rank];
        }
    }
    return longest;
}
