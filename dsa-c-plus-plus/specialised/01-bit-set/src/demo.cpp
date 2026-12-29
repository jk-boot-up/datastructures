/** Follows the ticket office of a cinema. */
#include <iostream>

#include "bit_set.hpp"
#include "costs.hpp"
#include "mixed.hpp"

static void print_row(const BitSet &booked, const char *text) {
    std::cout << "  ";
    for (int seat = 0; seat < booked.size(); seat++) {
        std::cout << (booked.contains(seat) ? '1' : '0');
    }
    std::cout << "  " << text << '\n';
}

/** Prints the seats turned around, 1 for free, and moved to the left by some places. */
static void print_turned(const BitSet &booked, int moved, const char *text) {
    std::cout << "  ";
    for (int seat = moved; seat < booked.size() + moved; seat++) {
        std::cout << (seat < booked.size() && !booked.contains(seat) ? '1' : '0');
    }
    std::cout << "  " << text << '\n';
}

int main() {
    std::cout << "A row in a cinema\n";
    std::cout << "  a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat\n";
    BitSet afternoon(16), evening(16);
    print_row(afternoon, "nobody has booked yet, and all 16 seats are in one number");

    std::cout << "\nBooking a seat\n";
    afternoon.add(3);
    print_row(afternoon, "seat 3 is booked: turn bit 3 on");
    for (int seat : {0, 2, 4, 5, 8}) {
        afternoon.add(seat);
    }
    print_row(afternoon, "and then the seats 0, 2, 4, 5 and 8");
    std::cout << "  is seat 4 taken? " << (afternoon.contains(4) ? "yes" : "no") << "; and seat 7? " << (afternoon.contains(7) ? "yes" : "no") << '\n';

    std::cout << "\nTwo seats side by side\n";
    std::cout << "  the first free seat is " << afternoon.next_free(0) << ", but Ann and Ben want to sit together\n";
    print_turned(afternoon, 0, "turn all bits around: 1 is free now");
    print_turned(afternoon, 1, "and move them one place to the left, so that each seat sees its neighbour");
    std::cout << "  where both have a 1, two seats are free: the first ones are " << afternoon.first_free_pair() << " and "
              << afternoon.first_free_pair() + 1 << '\n';

    std::cout << "\nThe same seat twice\n";
    for (int seat : {1, 6, 7}) {
        evening.add(seat);
    }
    std::cout << "  Cat comes in the afternoon and in the evening, and wants the same seat\n";
    print_row(afternoon, "the afternoon");
    print_row(evening, "the evening");
    evening.add_all(afternoon);
    print_row(evening, "booked in one of them, or in both; that is one single step for all seats");
    std::cout << "  the first seat that is free both times is " << evening.next_free(0) << '\n';

    std::cout << "\nHow many are booked?\n";
    std::cout << "  turn off the last bit that is on, again and again, until none is left: " << afternoon.count() << " times, so "
              << afternoon.count() << " seats\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000000;
    BitSet hall(n);
    for (int seat = 0; seat < n; seat++) {
        if (seat % 10000 != 9999) {
            hall.add(seat);
        }
    }
    std::cout << "  a million seats take 125,000 bytes, and with one byte for each it would be a million\n";
    std::cout << "  to put two such sets together takes " << n / 64 << " steps, for each does 64 seats at once\n";
    static int order[1000];
    static long costs[1000];
    mixed_order(order, 1000);
    for (int i = 0; i < 1000; i++) {
        int from = 1000 * order[i];
        costs[i] = hall.next_free(from) / 64 - from / 64 + 1;           /* one look at each word on the way */
    }
    print_costs("only each 10,000th seat is free; the next free one is found after", costs, 1000, "looks");
    std::cout << "  contains, add and remove: always O(1)\n";
    std::cout << "  next_free: best O(1), worst O(n / 64); add_all and keep_common: always O(n / 64)\n";
    std::cout << "  space: O(n), one bit for each number that could be in the set, whether it is or not\n";
    std::cout << "  so it is a bad choice for a few very large numbers\n";
    std::cout << "  already in C++: std::bitset, with a size that is fixed in the program, and std::vector<bool>\n";
    return 0;
}
