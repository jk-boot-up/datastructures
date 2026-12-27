/** Follows a small library that works out a book's shelf from its title instead of searching for it. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "hash_table.h"

static const char *BOOKS[][2] = {{"Emma", "Austen"}, {"Dracula", "Stoker"}, {"Ulysses", "Joyce"},
    {"Persuasion", "Austen"}, {"Middlemarch", "Eliot"}, {"Ivanhoe", "Scott"}, {"Beloved", "Morrison"}};

/** One edition of a book: a key type of our own, with a hash and a comparison that use the same members. */
typedef struct {
    const char *title;
    int year;
} Edition;

static unsigned hash_edition(const void *key) {
    const Edition *e = key;
    return 31 * hash_string(e->title) + (unsigned) e->year;
}

static int equal_editions(const void *a, const void *b) {
    const Edition *x = a, *y = b;
    return x->year == y->year && strcmp(x->title, y->title) == 0;
}

static void open_library(HashTable *library) {
    create(library, hash_string, equal_strings);
}

/** The shelves that are not empty, one to a line. */
static void show(const HashTable *library) {
    for (int b = 0; b < library->capacity; b++) {
        if (library->buckets[b] != NULL) {
            printf("    shelf %d: ", b);
            for (const struct node *node = library->buckets[b]; node != NULL; node = node->next) {
                printf("%s%s", (const char *) node->key, node->next != NULL ? " -> " : "\n");
            }
        }
    }
}

/** The comparisons a search makes: the keys in the chain up to the one sought, or all of them. */
static int comparisons(const HashTable *library, const char *key) {
    int n = 0;
    for (const struct node *node = library->buckets[bucket_of(library, key)]; node != NULL; node = node->next) {
        n++;
        if (strcmp(node->key, key) == 0) {
            break;
        }
    }
    return n;
}

int main(void) {
    const void *author = NULL;
    printf("Looking along every shelf\n");
    printf("  1,000 books in the order they arrived: finding one takes 500.5 comparisons on average\n");
    printf("  sorting them helps, but then every new book has to be squeezed into its place\n");

    printf("\nA sum that names the shelf\n");
    HashTable library;
    open_library(&library);
    printf("  \"Emma\": E is 69, m is 109, m is 109, a is 97\n");
    printf("  ((69 x 31 + 109) x 31 + 109) x 31 + 97 = %u\n", hash_string("Emma"));
    printf("  divided by 8 shelves, the remainder is %d: Emma goes on shelf %d\n", bucket_of(&library, "Emma"), bucket_of(&library, "Emma"));
    for (int i = 0; i < 5; i++) {
        put(&library, BOOKS[i][0], BOOKS[i][1]);
    }
    printf("  five books, each on the shelf its title gives:\n");
    show(&library);

    printf("\nTwo books, one shelf\n");
    put(&library, BOOKS[5][0], BOOKS[5][1]);
    printf("  Ivanhoe gives shelf %d too, so the two make a chain:\n", bucket_of(&library, "Ivanhoe"));
    show(&library);
    get(&library, "Emma", &author);
    printf("  get Emma: %s, after %d comparisons, one call for each, because Ivanhoe is looked at first\n",
           (const char *) author, comparisons(&library, "Emma"));
    printf("  get Walden: %s, after %d comparisons, because its shelf is empty\n",
           get(&library, "Walden", &author) == STATUS_NOT_FOUND ? "not found" : "found", comparisons(&library, "Walden"));

    printf("\nMore shelves\n");
    int before = library.size;
    put(&library, BOOKS[6][0], BOOKS[6][1]);
    printf("  a seventh book would be more than 3 for every 4 shelves, so there are now %d shelves\n", library.capacity);
    printf("  every title is divided by 16 instead of 8, and %d books are put in place again:\n", before);
    show(&library);
    printf("  Emma and Ivanhoe are no longer together\n");

    printf("\nChanged and taken away\n");
    printf("  put Emma again, by Jane Austen: %s, and there are still %d books\n",
           put(&library, "Emma", "Jane Austen") == STATUS_REPLACED ? "replaced" : "added", library.size);
    delete_key(&library, "Dracula");
    printf("  delete Dracula: its node is freed, and %d are left\n", library.size);
    printf("  get Dracula: %s\n", get(&library, "Dracula", &author) == STATUS_NOT_FOUND ? "not found" : "found");
    destroy(&library);

    printf("\nAny key with a hash\n");
    static const Edition OLD = {"Emma", 1815}, NEW = {"Emma", 1996};
    HashTable editions;
    create(&editions, hash_edition, equal_editions);
    put(&editions, &OLD, "basement");
    put(&editions, &NEW, "front desk");
    const Edition wanted = {"Emma", 1815};
    get(&editions, &wanted, &author);
    printf("  a struct with a title and a year as the key: where is the 1815 Emma? %s\n", (const char *) author);
    printf("  the table is given a hash function and a comparison, and both use the title and the year\n");
    printf("  if they disagreed, equal keys could be sent to different shelves\n");
    destroy(&editions);

    printf("\nGood days and bad days\n");
    static char ordinary[1000][12], same_hash[1024][21];
    static long fair[1000], unlucky[1024];
    HashTable spread, piled;
    open_library(&spread);
    open_library(&piled);
    for (int i = 0; i < 1000; i++) {
        snprintf(ordinary[i], sizeof ordinary[i], "book %d", i);
        put(&spread, ordinary[i], "someone");
    }
    for (int i = 0; i < 1024; i++) {        /* "Aa" and "BB" count the same, so all of these have one hash */
        for (int bit = 0; bit < 10; bit++) {
            strcat(same_hash[i], (i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        put(&piled, same_hash[i], "someone");
    }
    long deepest = 0;
    for (int i = 0; i < 1000; i++) {
        fair[i] = comparisons(&spread, ordinary[i]);
        deepest = fair[i] > deepest ? fair[i] : deepest;
    }
    for (int i = 0; i < 1024; i++) {
        unlucky[i] = comparisons(&piled, same_hash[i]);
    }
    print_costs("get among 1,000 ordinary titles", fair, 1000, "comparisons");
    print_costs("get among 1,024 titles chosen to have one hash", unlucky, 1024, "comparisons");
    printf("  \"Aa\" and \"BB\" have the same hash, so any mixture of them does too: one chain of 1,024\n");
    printf("  get, put and delete: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely\n");
    printf("  call stack: one call for each node, so %ld deep in the fair table and 1,024 in the unlucky one\n", deepest);
    printf("  space: O(n), with %d shelves for 1,000 books\n", spread.capacity);
    printf("  already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch\n");
    destroy(&spread);
    destroy(&piled);
    return 0;
}
