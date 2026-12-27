/** Follows a small desk that has room for three books, and what happens when a fourth is fetched. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "lru_cache.h"

/** A book: a type of our own, to show that the values can be any type. */
typedef struct {
    const char *title;
    int pages;
} Book;

static const Book SOME_BOOK = {"a book", 300};
#define TEXT (&SOME_BOOK)

static unsigned hash_int(const void *key) {
    return (unsigned) *(const int *) key;
}

static int equal_ints(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static void clear_desk(LruCache *desk, int room) {
    create(desk, room, hash_string, equal_strings);
}

/** Reads a book: from the desk if it is there, or else from the library, and says which. */
static void read(LruCache *desk, const char *title) {
    const void *text;
    if (get(desk, title, &text) == STATUS_OK) {
        printf("  read %s: on the desk", title);
    } else {
        printf("  read %s: fetched from the library", title);
        if (desk->size == desk->capacity) {
            printf(", and %s goes back", (const char *) desk->oldest->key);
        }
        put(desk, title, TEXT);
    }
    printf("; newest to oldest: ");
    for (const struct entry *entry = desk->newest; entry != NULL; entry = entry->older) {
        printf("%s%s", (const char *) entry->key, entry->older != NULL ? ", " : "\n");
    }
}

/** How many of 1,000 reads found their book on a desk of the given size. */
static int hits(int room, int favourites) {
    static char title[1000][16];
    const void *text;
    LruCache desk;
    clear_desk(&desk, room);
    int hits = 0;
    for (int i = 0; i < 1000; i++) {
        if (!favourites) {
            snprintf(title[i], sizeof title[i], "part %d", i % 4);
        } else if (i % 4 == 3) {
            snprintf(title[i], sizeof title[i], "new book %d", i);
        } else {
            snprintf(title[i], sizeof title[i], "favourite %d", i % 2);
        }
        if (get(&desk, title[i], &text) == STATUS_OK) {
            hits++;
        } else {
            put(&desk, title[i], TEXT);
        }
    }
    destroy(&desk);
    return hits;
}

/** The comparisons needed to find a key: its place in its chain. */
static int comparisons(const LruCache *desk, const char *title) {
    int n = 1;
    for (const struct entry *entry = desk->buckets[bucket_of(desk, title)]; strcmp(entry->key, title) != 0; entry = entry->next_in_chain) {
        n++;
    }
    return n;
}

int main(void) {
    printf("The library is far away\n");
    printf("  every book is in the library, but fetching one takes a long walk\n");
    printf("  the desk is close, with room for only three: which three should be on it?\n");
    printf("  a book that was just read is likely to be read again, so the one unread for longest goes back\n");

    printf("\nThree books on the desk\n");
    LruCache desk;
    clear_desk(&desk, 3);
    read(&desk, "Emma");
    read(&desk, "Dracula");
    read(&desk, "Ulysses");

    printf("\nReading one again\n");
    read(&desk, "Emma");
    printf("  Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front\n");

    printf("\nA fourth book\n");
    read(&desk, "Persuasion");
    printf("  Emma stays because it was read again; Dracula had been left alone for longest\n");
    read(&desk, "Dracula");
    destroy(&desk);

    printf("\nTwo structures, one set of books\n");
    printf("  a hash table alone finds a book in one step, but cannot say which is the oldest\n");
    printf("  a linked list alone knows the oldest, but has to be searched from one end\n");
    printf("  here every book is in both, so finding, moving and dropping it take a step each\n");

    printf("\nAny key, any value\n");
    static const int NUMBER[] = {101, 102, 103};
    static const Book BOOKS[] = {{"Emma", 474}, {"Dracula", 418}, {"Ulysses", 730}};
    const void *found = NULL;
    LruCache by_number;
    create(&by_number, 2, hash_int, equal_ints);
    put(&by_number, &NUMBER[0], &BOOKS[0]);
    put(&by_number, &NUMBER[1], &BOOKS[1]);
    get(&by_number, &NUMBER[0], &found);
    put(&by_number, &NUMBER[2], &BOOKS[2]);
    printf("  numbers as keys and structs as values, with room for two: adding 103 drops 102, and get 102 is a %s\n",
           get(&by_number, &NUMBER[1], &found) == STATUS_MISS ? "miss" : "hit");
    get(&by_number, &NUMBER[0], &found);
    printf("  number 101 is %s, %d pages\n", ((const Book *) found)->title, ((const Book *) found)->pages);
    destroy(&by_number);

    printf("\nGood days and bad days\n");
    printf("  1,000 reads, mostly of two favourites, on a desk for 3: %d found on the desk\n", hits(3, 1));
    printf("  1,000 reads, going round 4 books in order, on a desk for 3: %d found on the desk\n", hits(3, 0));
    printf("  each book is dropped just before it is wanted again; on a desk for 4: %d\n", hits(4, 0));
    enum { N = 1000 };
    static char title[3 * N][12];
    static long costs[N];
    LruCache big;
    clear_desk(&big, N);
    for (int i = 0; i < 3 * N; i++) {
        snprintf(title[i], sizeof title[i], "book %d", i);
        put(&big, title[i], TEXT);
    }
    for (int i = 0; i < N; i++) {
        costs[i] = comparisons(&big, title[2 * N + i]);
    }
    print_costs("finding one of 1,000", costs, N, "comparisons");
    printf("  get and put: O(1) on average, O(n) if every key has the same hash\n");
    printf("  space: O(capacity), three pointers for each entry, however many books the library has\n");
    printf("  already in C: nothing\n");
    destroy(&big);
    return 0;
}
