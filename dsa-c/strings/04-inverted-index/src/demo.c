/** Follows a program that makes the index at the back of a small cookbook. */
#include <stdio.h>

#include "costs.h"
#include "inverted_index.h"
#include "mixed.h"

static void print_pages(const int *pages, int n) {
    for (int i = 0; i < n; i++) {
        printf("%s%d", i > 0 ? ", " : "", pages[i]);
    }
    printf("%s", n == 0 ? "none" : "");
}

static void print_word(const InvertedIndex *index, const char *word) {
    const struct entry *entry = find_word(index, word);
    print_pages(entry->pages, entry->count);
}

static void print_both(const InvertedIndex *index, const char *word, const char *other) {
    int found[10];
    int n = pages_with_both(index, word, other, found);
    print_pages(found, n);
}

/** The steps through two lists side by side, until one of them ends. */
static int steps_through_both(const InvertedIndex *index, const char *word, const char *other) {
    const struct entry *a = find_word(index, word), *b = find_word(index, other);
    int steps = 0;
    for (int i = 0, k = 0; i < a->count && k < b->count; steps++) {
        int difference = a->pages[i] - b->pages[k];
        i += difference <= 0;
        k += difference >= 0;
    }
    return steps;
}

/** A made-up word for each number below 1,000: 407 is "eah". */
static void make_word(int n, char *word) {
    word[0] = (char) ('a' + n / 100);
    word[1] = (char) ('a' + n / 10 % 10);
    word[2] = (char) ('a' + n % 10);
}

int main(void) {
    static const char *const BOOK[] = {"Apple pie with cream", "Pear and apple salad", "Pear pie", "Cream of tomato soup", "Apple soup with cream"};
    InvertedIndex index, library;
    if (create(&index) != STATUS_OK || create(&library) != STATUS_OK) {
        return 1;
    }
    printf("A cookbook without an index\n");
    for (int i = 0; i < 5; i++) {
        if (add_page(&index, BOOK[i]) != STATUS_OK) {
            return 1;
        }
        printf("  page %d: %s\n", index.pages, BOOK[i]);
    }
    printf("  I have apples; what can I cook? without help, I have to read the whole book\n");

    printf("\nThe index at the back\n");
    printf("  so go through the book once, and write down for each word on which pages it is\n");
    const struct entry *all[20];
    sort_words(&index, all);
    for (int i = 0; i < index.words; i++) {
        printf("    %s ", all[i]->word);
        print_pages(all[i]->pages, all[i]->count);
        printf("\n");
    }
    printf("  a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted\n");

    printf("\nLooking up a word\n");
    printf("  apple is on the pages ");
    print_word(&index, "apple");
    printf("\n  banana? %s\n", find_word(&index, "banana") == NULL ? "it is nowhere in the book" : "yes");
    printf("  the words are in a hash table, so the right one is found at once\n");

    printf("\nTwo words at once\n");
    printf("  apples and cream: apple ");
    print_word(&index, "apple");
    printf(" and cream ");
    print_word(&index, "cream");
    printf("\n  walk through both lists side by side, and always go on where the page is smaller\n");
    printf("  both words are on the pages ");
    print_both(&index, "apple", "cream");
    printf(", found in %d steps\n  pears and cream: ", steps_through_both(&index, "apple", "cream"));
    print_both(&index, "pear", "cream");

    printf("\n\nOne more page\n");
    if (add_page(&index, "Pear cake with cream, cream, and more cream") != STATUS_OK) {
        return 1;
    }
    printf("  page 6 is about pear cake with cream, cream, and more cream\n");
    printf("  6 goes to the end of each list, and only once: cream ");
    print_word(&index, "cream");
    printf("\n  pears and cream: ");
    print_both(&index, "pear", "cream");
    destroy(&index);

    printf("\n\nGood days and bad days\n");
    enum { N = 1000 };
    static int order[N];
    static long costs[N];
    mixed_order(order, N);
    for (int p = 0; p < N; p++) {
        char page[401];
        for (int k = 0; k < 100; k++) {
            make_word(order[(7 * p + 131 * k + k * k) % N], page + 4 * k);
            page[4 * k + 3] = ' ';
        }
        page[400] = '\0';
        if (add_page(&library, page) != STATUS_OK) {
            return 1;
        }
    }
    printf("  a book with 1,000 pages and 100,000 words, %d of them different\n", library.words);
    int found = 0;
    for (int b = 0; b < library.bucket_count; b++) {
        long looks = 0;                         /* a word is found after all those before it in its bucket */
        for (const struct entry *e = library.buckets[b]; e != NULL; e = e->next) {
            costs[found++] = ++looks;
        }
    }
    print_costs("each word looked up once", costs, N, "looks, and reading the book takes 100,000");
    for (int i = 0; i < N; i++) {
        char word[4] = "", other[4] = "";
        make_word(i, word);
        make_word((i + 1) % N, other);
        costs[i] = steps_through_both(&library, word, other);
    }
    print_costs("pages with two words", costs, N, "steps");
    destroy(&library);
    printf("  find_word: best and average O(1), worst O(w) for w words, when all are in the same bucket\n");
    printf("  pages_with_both: O(a + b), for words on a and on b pages; add_page: O(1) on average for each word\n");
    printf("  space: O(p), one number for each word on each page\n");
    printf("  every search engine is built around such an index\n");
    printf("  already in C: nothing\n");
    return 0;
}
