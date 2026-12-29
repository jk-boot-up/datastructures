/** Follows the ticket office of a cinema. */
#include <stdio.h>

#include "bit_set.h"
#include "costs.h"
#include "mixed.h"

static void print_row(const BitSet *booked, const char *text) {
    printf("  ");
    for (int seat = 0; seat < booked->size; seat++) {
        printf("%d", contains(booked, seat));
    }
    printf("  %s\n", text);
}

/** Prints the seats turned around, 1 for free, and moved to the left by some places. */
static void print_turned(const BitSet *booked, int moved, const char *text) {
    printf("  ");
    for (int seat = moved; seat < booked->size + moved; seat++) {
        printf("%d", seat < booked->size && !contains(booked, seat));
    }
    printf("  %s\n", text);
}

int main(void) {
    static const int AFTERNOON[] = {0, 2, 4, 5, 8}, EVENING[] = {1, 6, 7};
    enum { N = 1000000 };
    BitSet afternoon, evening, hall;
    if (create(&afternoon, 16) != STATUS_OK || create(&evening, 16) != STATUS_OK || create(&hall, N) != STATUS_OK) {
        return 1;
    }
    printf("A row in a cinema\n");
    printf("  a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat\n");
    print_row(&afternoon, "nobody has booked yet, and all 16 seats are in one number");

    printf("\nBooking a seat\n");
    add(&afternoon, 3);
    print_row(&afternoon, "seat 3 is booked: turn bit 3 on");
    for (int i = 0; i < 5; i++) {
        add(&afternoon, AFTERNOON[i]);
    }
    print_row(&afternoon, "and then the seats 0, 2, 4, 5 and 8");
    printf("  is seat 4 taken? %s; and seat 7? %s\n", contains(&afternoon, 4) ? "yes" : "no", contains(&afternoon, 7) ? "yes" : "no");

    printf("\nTwo seats side by side\n");
    printf("  the first free seat is %d, but Ann and Ben want to sit together\n", next_free(&afternoon, 0));
    print_turned(&afternoon, 0, "turn all bits around: 1 is free now");
    print_turned(&afternoon, 1, "and move them one place to the left, so that each seat sees its neighbour");
    int pair = first_free_pair(&afternoon);
    printf("  where both have a 1, two seats are free: the first ones are %d and %d\n", pair, pair + 1);

    printf("\nThe same seat twice\n");
    for (int i = 0; i < 3; i++) {
        add(&evening, EVENING[i]);
    }
    printf("  Cat comes in the afternoon and in the evening, and wants the same seat\n");
    print_row(&afternoon, "the afternoon");
    print_row(&evening, "the evening");
    add_all(&evening, &afternoon);
    print_row(&evening, "booked in one of them, or in both; that is one single step for all seats");
    printf("  the first seat that is free both times is %d\n", next_free(&evening, 0));

    printf("\nHow many are booked?\n");
    printf("  turn off the last bit that is on, again and again, until none is left: %d times, so %d seats\n", count(&afternoon), count(&afternoon));
    destroy(&afternoon);
    destroy(&evening);

    printf("\nGood days and bad days\n");
    for (int seat = 0; seat < N; seat++) {
        if (seat % 10000 != 9999) {
            add(&hall, seat);
        }
    }
    printf("  a million seats take 125,000 bytes, and with one byte for each it would be a million\n");
    printf("  to put two such sets together takes %d steps, for each does 64 seats at once\n", hall.word_count);
    static int order[1000];
    static long costs[1000];
    mixed_order(order, 1000);
    for (int i = 0; i < 1000; i++) {
        int from = 1000 * order[i];
        costs[i] = next_free(&hall, from) / 64 - from / 64 + 1;         /* one look at each word on the way */
    }
    destroy(&hall);
    print_costs("only each 10,000th seat is free; the next free one is found after", costs, 1000, "looks");
    printf("  contains, add and take_out: always O(1)\n");
    printf("  next_free: best O(1), worst O(n / 64); add_all and keep_common: always O(n / 64)\n");
    printf("  space: O(n), one bit for each number that could be in the set, whether it is or not\n");
    printf("  so it is a bad choice for a few very large numbers\n");
    printf("  already in C: nothing for a set, but the operators for bits: and, or, not, and moving to the left and right\n");
    return 0;
}
