/** Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. */
#include <stdio.h>
#include <stdlib.h>

#include "bloom_filter.h"
#include "costs.h"

/** A page of a website: a type of our own, with a hash that uses all its members. */
typedef struct {
    const char *site;
    int number;
} Page;

static unsigned hash_page(const void *element) {
    const Page *page = element;
    return 31 * hash_string(page->site) + (unsigned) page->number;
}

static void open_filter(BloomFilter *filter, int size, int hashes) {
    if (create(filter, size, hashes, hash_string) != STATUS_OK) {
        printf("no memory\n");
        exit(1);
    }
}

static void print_bits(const BloomFilter *seen) {
    for (int i = 0; i < seen->size; i++) {
        printf("%s%d", i > 0 && i % 8 == 0 ? " " : "", is_on(seen, i));
    }
    printf("\n");
}

static void print_places(const BloomFilter *seen, const char *address) {
    printf("%d, %d and %d", place_of(seen, address, 0), place_of(seen, address, 1), place_of(seen, address, 2));
}

static const char *answer(int might_contain) {
    return might_contain ? "probably" : "certainly not";
}

/** An address for each number, valid until the next call. */
static const char *address(int n) {
    static char text[40];
    snprintf(text, sizeof text, "site-%d.org/page", n);
    return text;
}

/** Remembers 1,000 addresses, and counts for how many of 10,000 others the answer is a wrong yes. */
static int wrong(int size, int hashes) {
    BloomFilter seen;
    int wrong = 0;
    open_filter(&seen, size, hashes);
    for (int i = 0; i < 1000; i++) {
        add(&seen, address(i));
    }
    for (int i = 1000; i < 11000; i++) {
        wrong += might_contain(&seen, address(i));
    }
    destroy(&seen);
    return wrong;
}

/** The first bit that is off ends the search. */
static int looks(const BloomFilter *seen, const char *address) {
    int n = 1;
    while (n < seen->hashes && is_on(seen, place_of(seen, address, n - 1))) {
        n++;
    }
    return n;
}

int main(void) {
    static const char *const SITES[] = {"cats.org", "cake.org", "book.org"};
    BloomFilter seen, web;
    printf("Been there already?\n");
    printf("  a crawler reads a web page, finds links to others there, reads those, and so on\n");
    printf("  it must not read a page twice, so for each link it asks: have I been there already?\n");
    printf("  a list of a billion addresses with 50 letters each would take 50 gigabytes\n");

    printf("\nA row of bits\n");
    open_filter(&seen, 24, 3);
    printf("  so take only a row of bits, all of them off:  ");
    print_bits(&seen);
    for (int i = 0; i < 3; i++) {
        add(&seen, SITES[i]);
        printf("  %s gets three places, ", SITES[i]);
        print_places(&seen, SITES[i]);
        printf(":  ");
        print_bits(&seen);
    }
    printf("  the places come from the hash of the address, so they are always the same for the same address\n");

    printf("\nThe answer is no\n");
    printf("  dogs.org has the places ");
    print_places(&seen, "dogs.org");
    printf(", and the first one is off\n");
    printf("  so the crawler has been there: %s\n", answer(might_contain(&seen, "dogs.org")));

    printf("\nThe answer is yes, probably\n");
    printf("  cake.org: all three are on, so the crawler has been there: %s\n", answer(might_contain(&seen, "cake.org")));
    printf("  food.org has the places ");
    print_places(&seen, "food.org");
    printf(", and they are on: %s\n", answer(might_contain(&seen, "food.org")));
    printf("  but it has never been there! cats.org and book.org have turned these bits on\n");
    printf("  so now and then a page is left out by mistake, but no page is ever read twice\n");
    destroy(&seen);

    printf("\nNothing can be taken out\n");
    printf("  to forget book.org, its bits would have to go off, but cake.org needs one of them too\n");

    printf("\nHow many bits\n");
    printf("  remember 1,000 addresses, and then ask for 10,000 others:\n");
    printf("    5 bits for each address and 3 places: %d wrong answers\n", wrong(5000, 3));
    printf("    10 bits and 7 places: %d wrong answers\n", wrong(10000, 7));
    printf("    20 bits and 14 places: %d wrong answers\n", wrong(20000, 14));
    printf("  with 10 bits each, a billion addresses take little more than one gigabyte\n");

    printf("\nAny element with a hash\n");
    BloomFilter pages;
    if (create(&pages, 100, 7, hash_page) != STATUS_OK) {
        return 1;
    }
    add(&pages, &(Page) {"cats.org", 1});
    printf("  a filter for pages: page 1 of cats.org? %s\n", answer(might_contain(&pages, &(Page) {"cats.org", 1})));
    printf("  page 2 of cats.org? %s\n", answer(might_contain(&pages, &(Page) {"cats.org", 2})));
    destroy(&pages);

    printf("\nGood days and bad days\n");
    static long costs[1000];
    open_filter(&web, 10000, 7);
    for (int i = 0; i < 1000; i++) {
        add(&web, address(i));
    }
    for (int i = 0; i < 1000; i++) {
        costs[i] = looks(&web, address(i));
    }
    print_costs("1,000 addresses it has seen", costs, 1000, "looks at a bit");
    for (int i = 0; i < 1000; i++) {
        costs[i] = looks(&web, address(1000 + i));
    }
    print_costs("1,000 new ones", costs, 1000, "looks at a bit");
    destroy(&web);
    printf("  add: always O(k) for k places; might_contain: best O(1), average and worst O(k)\n");
    printf("  it does not matter how many addresses there are, or how long the list would be\n");
    printf("  space: O(m) for m bits, and none for the elements\n");
    printf("  already in C: nothing\n");
    return 0;
}
