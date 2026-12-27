/** Follows a small desk that has room for three books, and what happens when a fourth is fetched. */
#include <iostream>

#include "costs.hpp"
#include "lru_cache.hpp"

/** A book: a type of our own, to show that the values can be any type. */
struct Book {
    std::string title;
    int pages;
};

using Desk = LruCache<std::string, Book>;

static Book book(const std::string &title) {
    return Book{title, 300};
}

static std::string oldest(const Desk &desk) {
    const Desk::Entry *entry = desk.newest();
    while (entry->older != nullptr) {
        entry = entry->older;
    }
    return entry->key;
}

/** Reads a book: from the desk if it is there, or else from the library, and says which. */
static void read(Desk &desk, const std::string &title) {
    std::cout << "  read " << title;
    if (desk.get(title) != nullptr) {
        std::cout << ": on the desk";
    } else {
        std::cout << ": fetched from the library";
        if (desk.size() == 3) {
            std::cout << ", and " << oldest(desk) << " goes back";
        }
        desk.put(title, book(title));
    }
    std::cout << "; newest to oldest: ";
    for (const Desk::Entry *entry = desk.newest(); entry != nullptr; entry = entry->older) {
        std::cout << entry->key << (entry->older != nullptr ? ", " : "\n");
    }
}

/** How many of 1,000 reads found their book on a desk of the given size. */
static int hits(int room, bool favourites) {
    Desk desk(room);
    int hits = 0;
    for (int i = 0; i < 1000; i++) {
        std::string title = !favourites ? "part " + std::to_string(i % 4)
                          : i % 4 == 3  ? "new book " + std::to_string(i)
                                        : "favourite " + std::to_string(i % 2);
        if (desk.get(title) != nullptr) {
            hits++;
        } else {
            desk.put(title, book(title));
        }
    }
    return hits;
}

/** The comparisons needed to find a key: its place in its chain. */
static int comparisons(const Desk &desk, const std::string &title) {
    int n = 1;
    for (const Desk::Entry *entry = desk.chain_of(title); entry->key != title; entry = entry->next_in_chain) {
        n++;
    }
    return n;
}

int main() {
    std::cout << "The library is far away\n";
    std::cout << "  every book is in the library, but fetching one takes a long walk\n";
    std::cout << "  the desk is close, with room for only three: which three should be on it?\n";
    std::cout << "  a book that was just read is likely to be read again, so the one unread for longest goes back\n";

    std::cout << "\nThree books on the desk\n";
    Desk desk(3);
    read(desk, "Emma");
    read(desk, "Dracula");
    read(desk, "Ulysses");

    std::cout << "\nReading one again\n";
    read(desk, "Emma");
    std::cout << "  Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front\n";

    std::cout << "\nA fourth book\n";
    read(desk, "Persuasion");
    std::cout << "  Emma stays because it was read again; Dracula had been left alone for longest\n";
    read(desk, "Dracula");

    std::cout << "\nTwo structures, one set of books\n";
    std::cout << "  a hash table alone finds a book in one step, but cannot say which is the oldest\n";
    std::cout << "  a linked list alone knows the oldest, but has to be searched from one end\n";
    std::cout << "  here every book is in both, so finding, moving and dropping it take a step each\n";

    std::cout << "\nAny key, any value\n";
    LruCache<int, Book> by_number(2);
    by_number.put(101, {"Emma", 474});
    by_number.put(102, {"Dracula", 418});
    by_number.get(101);
    by_number.put(103, {"Ulysses", 730});
    std::cout << "  LruCache<int, Book> with room for two: adding number 103 drops 102, and get(102) finds "
              << (by_number.get(102) == nullptr ? "nothing" : "a book") << '\n';
    std::cout << "  number 101 is " << by_number.get(101)->title << ", " << by_number.get(101)->pages << " pages\n";

    std::cout << "\nGood days and bad days\n";
    std::cout << "  1,000 reads, mostly of two favourites, on a desk for 3: " << hits(3, true) << " found on the desk\n";
    std::cout << "  1,000 reads, going round 4 books in order, on a desk for 3: " << hits(3, false) << " found on the desk\n";
    std::cout << "  each book is dropped just before it is wanted again; on a desk for 4: " << hits(4, false) << '\n';
    const int n = 1000;
    static long costs[n];
    Desk big(n);
    for (int i = 0; i < 3 * n; i++) {
        big.put("book " + std::to_string(i), book("one"));
    }
    for (int i = 0; i < n; i++) {
        costs[i] = comparisons(big, "book " + std::to_string(2 * n + i));
    }
    print_costs("finding one of 1,000", costs, n, "comparisons");
    std::cout << "  get and put: O(1) on average, O(n) if every key has the same hash\n";
    std::cout << "  space: O(capacity), three pointers for each entry, however many books the library has\n";
    std::cout << "  already in C++: nothing ready-made; std::list with std::unordered_map is the usual pair\n";
    return 0;
}
