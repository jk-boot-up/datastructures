/** Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. */
#include <iostream>
#include <string>

#include "bloom_filter.hpp"
#include "costs.hpp"

using Filter = BloomFilter<std::string>;

/** A page of a website: a type of our own, with a hash that uses all its members. */
struct Page {
    std::string site;
    int number;
};

static unsigned hash_of(const Page &page) {
    return 31 * hash_of(page.site) + static_cast<unsigned>(page.number);
}

static std::string bits(const Filter &seen) {
    std::string out;
    for (int i = 0; i < seen.size(); i++) {
        out += i > 0 && i % 8 == 0 ? " " : "";
        out += seen.is_on(i) ? '1' : '0';
    }
    return out;
}

static std::string places(const Filter &seen, const std::string &address) {
    return std::to_string(seen.place(address, 0)) + ", " + std::to_string(seen.place(address, 1)) + " and " + std::to_string(seen.place(address, 2));
}

static const char *answer(bool might_contain) {
    return might_contain ? "probably" : "certainly not";
}

/** An address for each number. */
static std::string address(int n) {
    return "site-" + std::to_string(n) + ".org/page";
}

/** Remembers 1,000 addresses, and counts for how many of 10,000 others the answer is a wrong yes. */
static int wrong(Filter &&seen) {
    for (int i = 0; i < 1000; i++) {
        seen.add(address(i));
    }
    int wrong = 0;
    for (int i = 1000; i < 11000; i++) {
        wrong += seen.might_contain(address(i));
    }
    return wrong;
}

/** The first bit that is off ends the search. */
static int looks(const Filter &seen, const std::string &address) {
    int n = 1;
    while (n < seen.hashes() && seen.is_on(seen.place(address, n - 1))) {
        n++;
    }
    return n;
}

int main() {
    std::cout << "Been there already?\n";
    std::cout << "  a crawler reads a web page, finds links to others there, reads those, and so on\n";
    std::cout << "  it must not read a page twice, so for each link it asks: have I been there already?\n";
    std::cout << "  a list of a billion addresses with 50 letters each would take 50 gigabytes\n";

    std::cout << "\nA row of bits\n";
    Filter seen(24, 3);
    std::cout << "  so take only a row of bits, all of them off:  " << bits(seen) << '\n';
    for (const char *address : {"cats.org", "cake.org", "book.org"}) {
        seen.add(address);
        std::cout << "  " << address << " gets three places, " << places(seen, address) << ":  " << bits(seen) << '\n';
    }
    std::cout << "  the places come from the hash of the address, so they are always the same for the same address\n";

    std::cout << "\nThe answer is no\n";
    std::cout << "  dogs.org has the places " << places(seen, "dogs.org") << ", and the first one is off\n";
    std::cout << "  so the crawler has been there: " << answer(seen.might_contain("dogs.org")) << '\n';

    std::cout << "\nThe answer is yes, probably\n";
    std::cout << "  cake.org: all three are on, so the crawler has been there: " << answer(seen.might_contain("cake.org")) << '\n';
    std::cout << "  food.org has the places " << places(seen, "food.org") << ", and they are on: " << answer(seen.might_contain("food.org")) << '\n';
    std::cout << "  but it has never been there! cats.org and book.org have turned these bits on\n";
    std::cout << "  so now and then a page is left out by mistake, but no page is ever read twice\n";

    std::cout << "\nNothing can be taken out\n";
    std::cout << "  to forget book.org, its bits would have to go off, but cake.org needs one of them too\n";

    std::cout << "\nHow many bits\n";
    std::cout << "  remember 1,000 addresses, and then ask for 10,000 others:\n";
    std::cout << "    5 bits for each address and 3 places: " << wrong(Filter(5000, 3)) << " wrong answers\n";
    std::cout << "    10 bits and 7 places: " << wrong(Filter(10000, 7)) << " wrong answers\n";
    std::cout << "    20 bits and 14 places: " << wrong(Filter(20000, 14)) << " wrong answers\n";
    std::cout << "  with 10 bits each, a billion addresses take little more than one gigabyte\n";

    std::cout << "\nAny element with a hash\n";
    BloomFilter<Page> pages(100, 7);
    pages.add({"cats.org", 1});
    std::cout << "  BloomFilter<Page>: page 1 of cats.org? " << answer(pages.might_contain({"cats.org", 1})) << '\n';
    std::cout << "  page 2 of cats.org? " << answer(pages.might_contain({"cats.org", 2})) << '\n';

    std::cout << "\nGood days and bad days\n";
    Filter web(10000, 7);
    for (int i = 0; i < 1000; i++) {
        web.add(address(i));
    }
    static long costs[1000];
    for (int i = 0; i < 1000; i++) {
        costs[i] = looks(web, address(i));
    }
    print_costs("1,000 addresses it has seen", costs, 1000, "looks at a bit");
    for (int i = 0; i < 1000; i++) {
        costs[i] = looks(web, address(1000 + i));
    }
    print_costs("1,000 new ones", costs, 1000, "looks at a bit");
    std::cout << "  add: always O(k) for k places; might_contain: best O(1), average and worst O(k)\n";
    std::cout << "  it does not matter how many addresses there are, or how long the list would be\n";
    std::cout << "  space: O(m) for m bits, and none for the elements\n";
    std::cout << "  already in C++: nothing, but the library Boost has a bloom::filter\n";
    return 0;
}
