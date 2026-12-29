/** Follows the owner of a website who wants to know how many different people have come. */
#include <stdio.h>
#include <stdlib.h>

#include "costs.h"
#include "hyperloglog.h"

/** Somebody from a town: a type of our own, with a hash that uses all its members. */
typedef struct {
    const char *name;
    const char *town;
} Visitor;

static unsigned hash_visitor(const void *element) {
    const Visitor *visitor = element;
    return 31 * hash_string(visitor->name) + hash_string(visitor->town);
}

static void open_counter(HyperLogLog *counter, int bits) {
    if (create(counter, bits, hash_string) != STATUS_OK) {
        printf("no memory\n");
        exit(1);
    }
}

static void print_drawers(const HyperLogLog *site) {
    printf("    ");
    for (int i = 0; i < site->count; i++) {
        printf("%s%d", i > 0 ? " " : "", site->drawers[i]);
    }
    printf("\n");
}

/** Prints the first 14 bits of a hash, with a space behind the four that pick the drawer. */
static void print_tosses(uint32_t hash) {
    for (int i = 0; i < 14; i++) {
        printf("%s%d", i == 4 ? " " : "", (int) (hash >> (31 - i) & 1));
    }
}

static void add_visitors(HyperLogLog *site, int from, int to) {
    for (int i = from; i < to; i++) {
        char name[30];
        snprintf(name, sizeof name, "visitor-%d", i);
        add(site, name);
    }
}

int main(void) {
    static const char *const NAMES[] = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus", "Hal", "Ida", "Jon", "Kim", "Leo", "Mia", "Ned", "Oda", "Pam"};
    HyperLogLog site, monday, tuesday, year;
    printf("How many people were here?\n");
    printf("  a website wants to know how many different people came today, and many of them come again and again\n");
    printf("  so a counter is not enough, and a list of all names would be very long\n");

    printf("\nTossing a coin\n");
    printf("  somebody says: I have tossed a coin, and there were five zeros in a row before the first one\n");
    printf("  that happens only once in 32 times, so they have surely tossed it often\n");
    printf("  the hash of a name is like a row of tosses, and always the same one for the same name\n");

    printf("\nSixteen drawers\n");
    open_counter(&site, 4);
    printf("  one number alone could be luck, so take 16 drawers; the first four bits pick the drawer\n");
    printf("  in the other bits, find the place of the first one, and the drawer keeps the largest place:\n");
    for (int i = 0; i < 4; i++) {
        uint32_t hash = mixed_hash(&site, NAMES[i]);
        add(&site, NAMES[i]);
        printf("    %s ", NAMES[i]);
        print_tosses(hash);
        printf("  drawer %d has %d\n", (int) (hash >> 28), site.drawers[hash >> 28]);
    }
    printf("  Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays\n");

    printf("\nComing again\n");
    for (int i = 0; i < 100; i++) {
        add(&site, "Ben");
    }
    printf("  Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes\n");
    print_drawers(&site);

    printf("\nHow many were there?\n");
    for (int i = 0; i < 16; i++) {
        add(&site, NAMES[i]);
    }
    printf("  twelve more people come, Eve to Pam:\n");
    print_drawers(&site);
    printf("  6 drawers are still empty, and from that it says: about %ld people, and there were 16\n", estimate(&site));
    printf("  with more people, no drawer is empty, and then the numbers in the drawers tell how many there were\n");
    destroy(&site);

    printf("\nMonday and Tuesday\n");
    open_counter(&monday, 10);
    open_counter(&tuesday, 10);
    add_visitors(&monday, 0, 60000);
    add_visitors(&tuesday, 40000, 100000);
    printf("  now with 1,024 drawers: 60,000 people on Monday, and it says %ld\n", estimate(&monday));
    printf("  60,000 on Tuesday, and it says %ld\n", estimate(&tuesday));
    merge(&monday, &tuesday);
    printf("  20,000 of them came on both days, so do not add up; take the larger number of each two drawers\n");
    printf("  both days together: %ld, and there were 100,000\n", estimate(&monday));
    destroy(&monday);
    destroy(&tuesday);

    printf("\nAny element with a hash\n");
    HyperLogLog town;
    if (create(&town, 10, hash_visitor) != STATUS_OK) {
        return 1;
    }
    add(&town, &(Visitor) {"Ann", "Rome"});
    add(&town, &(Visitor) {"Ann", "Oslo"});
    add(&town, &(Visitor) {"Ann", "Rome"});
    printf("  a counter for visitors: Ann from Rome, Ann from Oslo, and Ann from Rome again: %ld people\n", estimate(&town));
    destroy(&town);

    printf("\nGood days and bad days\n");
    static long costs[1000];
    open_counter(&year, 10);
    for (int i = 0; i < 1000; i++) {
        add_visitors(&year, 1000 * i + 1, 1000 * i + 1001);
        long real = 1000L * (i + 1);
        costs[i] = labs(estimate(&year) - real) * 1000 / real;
    }
    destroy(&year);
    printf("  a million people come, and after each thousand of them, the number is wrong by so many of 1,000:\n");
    print_costs("  wrong by", costs, 1000, "of 1,000");
    printf("  with four times as many drawers, the mistakes are about half as large\n");
    printf("  add: always O(1), one drawer; estimate and merge: always O(m) for m drawers\n");
    printf("  space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people\n");
    printf("  already in C: nothing\n");
    return 0;
}
