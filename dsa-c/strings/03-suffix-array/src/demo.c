/** Follows a reader who looks for phrases in a book, wherever they begin. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "mixed.h"
#include "suffix_array.h"

/** A book of 1,000 words about the sea, with one treasure in it. */
static const char *make_book(void) {
    static const char *const WORDS[] = {"sea", "sun", "sand", "ship", "shell", "shark", "storm", "salt"};
    static char text[1000 * 9 + 1];
    static int order[1000];
    mixed_order(order, 1000);
    char *end = text;
    for (int i = 0; i < 1000; i++) {
        for (const char *letter = i == 777 ? "treasure" : WORDS[order[i] % 8]; *letter != '\0'; letter++) {
            *end++ = *letter;
        }
        *end++ = ' ';
    }
    *end = '\0';
    return text;
}

/** The looks of one search by halves: until the first ending with the phrase, or until the first one behind them. */
static int looks(const SuffixArray *endings, const char *phrase, int after) {
    int low = 0, high = endings->size, n = 0;
    for (; low < high; n++) {
        int middle = (low + high) / 2;
        int order = strncmp(endings->text + endings->starts[middle], phrase, strlen(phrase));
        if (order < 0 || (after && order == 0)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return n;
}

/** To know where a phrase is and how often, both ends of its row are looked for. */
static int looks_to_find(const SuffixArray *endings, const char *phrase) {
    return looks(endings, phrase, 0) + looks(endings, phrase, 1);
}

int main(void) {
    static const char TEXT[] = "banana";
    const char *book = make_book();
    SuffixArray endings, big;
    if (create(&endings, TEXT) != STATUS_OK || create(&big, book) != STATUS_OK) {
        return 1;
    }
    printf("A phrase can begin anywhere\n");
    printf("  a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word\n");
    printf("  without help, the whole book has to be read, for every phrase again\n");

    printf("\nAll endings of a text\n");
    printf("  take the text %s; it has %d endings, one from each letter on:\n", TEXT, endings.size);
    for (int i = 0; i < endings.size; i++) {
        printf("    %d %s\n", i, TEXT + i);
    }
    printf("  every phrase in the text is the beginning of one of them\n");

    printf("\nSorted as in a dictionary\n");
    for (int rank = 0; rank < endings.size; rank++) {
        printf("    %d %s\n", endings.starts[rank], TEXT + endings.starts[rank]);
    }
    printf("  only the numbers are stored, not the endings:");
    for (int rank = 0; rank < endings.size; rank++) {
        printf(" %d", endings.starts[rank]);
    }

    printf("\n\nFinding a phrase\n");
    int first = first_with(&endings, "an");
    printf("  where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary\n");
    printf("  all endings that begin with it stand together: it is at %d and %d, after %d looks\n", endings.starts[first],
           endings.starts[first + 1], looks_to_find(&endings, "an"));
    printf("  nan is there %d time, and nab %d times\n", count_phrase(&endings, "nan"), count_phrase(&endings, "nab"));

    printf("\nWhat is there twice\n");
    int place, length = longest_repeated(&endings, &place);
    printf("  endings that begin alike are neighbours, so compare each one with the next\n");
    printf("  the longest phrase that is there twice: %.*s\n", length, TEXT + place);

    printf("\nGood days and bad days\n");
    place = big.starts[first_with(&big, "treasure")];
    printf("  a book with %d letters: treasure is at %d, after %d looks, and reading up to it takes %d\n", big.size, place,
           looks_to_find(&big, "treasure"), place);
    static long costs[1000];
    for (int i = 0; i < 1000; i++) {
        char phrase[21];
        memcpy(phrase, book + 4 * i, 20);
        phrase[20] = '\0';
        costs[i] = looks_to_find(&big, phrase);
    }
    print_costs("1,000 other phrases of 20 letters", costs, 1000, "looks");
    destroy(&endings);
    destroy(&big);
    printf("  count_phrase and first_with: O(m log n), for a phrase of m letters in a text of n, at best and at worst\n");
    printf("  to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike\n");
    printf("  space: O(n), one number for each letter of the text\n");
    printf("  the price: when the text changes, the endings have to be sorted again\n");
    printf("  already in C: nothing\n");
    return 0;
}
