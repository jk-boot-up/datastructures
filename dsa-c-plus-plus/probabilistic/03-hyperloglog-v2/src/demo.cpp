/** Follows the owner of a website who wants to know how many different people have come. */
#include <cstdlib>
#include <iostream>
#include <string>

#include "costs.hpp"
#include "hyperloglog.hpp"

using Counter = HyperLogLog<std::string>;

/** Somebody from a town: a type of our own, with a hash that uses all its members. */
struct Visitor {
    std::string name;
    std::string town;
};

static unsigned hash_of(const Visitor &visitor) {
    return 31 * hash_of(visitor.name) + hash_of(visitor.town);
}

static void print_drawers(const Counter &site) {
    std::cout << "    ";
    for (int i = 0; i < site.drawers(); i++) {
        std::cout << (i > 0 ? " " : "") << site.drawer(i);
    }
    std::cout << '\n';
}

/** The first 14 bits of a hash, with a space behind the four that pick the drawer. */
static std::string tosses(std::uint32_t hash) {
    std::string out;
    for (int i = 0; i < 14; i++) {
        out += i == 4 ? " " : "";
        out += (hash >> (31 - i) & 1) == 1 ? '1' : '0';
    }
    return out;
}

static Counter visitors(int from, int to) {
    Counter site(10);
    for (int i = from; i < to; i++) {
        site.add("visitor-" + std::to_string(i));
    }
    return site;
}

int main() {
    const char *const names[] = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus", "Hal", "Ida", "Jon", "Kim", "Leo", "Mia", "Ned", "Oda", "Pam"};
    std::cout << "How many people were here?\n";
    std::cout << "  a website wants to know how many different people came today, and many of them come again and again\n";
    std::cout << "  so a counter is not enough, and a list of all names would be very long\n";

    std::cout << "\nTossing a coin\n";
    std::cout << "  somebody says: I have tossed a coin, and there were five zeros in a row before the first one\n";
    std::cout << "  that happens only once in 32 times, so they have surely tossed it often\n";
    std::cout << "  the hash of a name is like a row of tosses, and always the same one for the same name\n";

    std::cout << "\nSixteen drawers\n";
    Counter site(4);
    std::cout << "  one number alone could be luck, so take 16 drawers; the first four bits pick the drawer\n";
    std::cout << "  in the other bits, find the place of the first one, and the drawer keeps the largest place:\n";
    for (int i = 0; i < 4; i++) {
        std::uint32_t hash = site.mixed_hash(names[i]);
        int drawer = static_cast<int>(hash >> 28);
        site.add(names[i]);
        std::cout << "    " << names[i] << ' ' << tosses(hash) << "  drawer " << drawer << " has " << site.drawer(drawer) << '\n';
    }
    std::cout << "  Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays\n";

    std::cout << "\nComing again\n";
    for (int i = 0; i < 100; i++) {
        site.add("Ben");
    }
    std::cout << "  Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes\n";
    print_drawers(site);

    std::cout << "\nHow many were there?\n";
    for (const char *name : names) {
        site.add(name);
    }
    std::cout << "  twelve more people come, Eve to Pam:\n";
    print_drawers(site);
    std::cout << "  6 drawers are still empty, and from that it says: about " << site.estimate() << " people, and there were 16\n";
    std::cout << "  with more people, no drawer is empty, and then the numbers in the drawers tell how many there were\n";

    std::cout << "\nMonday and Tuesday\n";
    Counter monday = visitors(0, 60000), tuesday = visitors(40000, 100000);
    std::cout << "  now with 1,024 drawers: 60,000 people on Monday, and it says " << monday.estimate() << '\n';
    std::cout << "  60,000 on Tuesday, and it says " << tuesday.estimate() << '\n';
    monday.merge(tuesday);
    std::cout << "  20,000 of them came on both days, so do not add up; take the larger number of each two drawers\n";
    std::cout << "  both days together: " << monday.estimate() << ", and there were 100,000\n";

    std::cout << "\nAny element with a hash\n";
    HyperLogLog<Visitor> town(10);
    town.add({"Ann", "Rome"});
    town.add({"Ann", "Oslo"});
    town.add({"Ann", "Rome"});
    std::cout << "  HyperLogLog<Visitor>: Ann from Rome, Ann from Oslo, and Ann from Rome again: " << town.estimate() << " people\n";

    std::cout << "\nGood days and bad days\n";
    Counter year(10);
    static long costs[1000];
    for (int i = 0; i < 1000; i++) {
        for (int k = 1; k <= 1000; k++) {
            year.add("visitor-" + std::to_string(1000 * i + k));
        }
        long real = 1000L * (i + 1);
        costs[i] = std::labs(year.estimate() - real) * 1000 / real;
    }
    std::cout << "  a million people come, and after each thousand of them, the number is wrong by so many of 1,000:\n";
    print_costs("  wrong by", costs, 1000, "of 1,000");
    std::cout << "  with four times as many drawers, the mistakes are about half as large\n";
    std::cout << "  add: always O(1), one drawer; estimate and merge: always O(m) for m drawers\n";
    std::cout << "  space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
