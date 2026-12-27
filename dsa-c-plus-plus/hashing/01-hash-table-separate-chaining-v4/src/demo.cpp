/** Follows a small library that works out a book's shelf from its title instead of searching for it. */
#include <iostream>

#include "chained_hash_table.hpp"
#include "costs.hpp"

using Library = ChainedHashTable<std::string, std::string>;

static const char *const BOOKS[][2] = {{"Emma", "Austen"}, {"Dracula", "Stoker"}, {"Ulysses", "Joyce"},
    {"Persuasion", "Austen"}, {"Middlemarch", "Eliot"}, {"Ivanhoe", "Scott"}, {"Beloved", "Morrison"}};

/** One edition of a book: a key type of our own, with == and a hash that uses the same members. */
struct Edition {
    std::string title;
    int year;

    bool operator==(const Edition &) const = default;
};

static unsigned hash_of(const Edition &e) {
    return 31 * hash_of(e.title) + static_cast<unsigned>(e.year);
}

/** The shelves that are not empty, one to a line. */
static void show(const Library &library) {
    for (int b = 0; b < library.capacity(); b++) {
        if (library.chain(b) != nullptr) {
            std::cout << "    shelf " << b << ": ";
            for (const Library::Node *node = library.chain(b); node != nullptr; node = node->next) {
                std::cout << node->key << (node->next != nullptr ? " -> " : "\n");
            }
        }
    }
}

/** The comparisons a search makes: the keys in the chain up to the one sought, or all of them. */
static int comparisons(const Library &library, const std::string &key) {
    int n = 0;
    for (const Library::Node *node = library.chain(library.bucket_of(key)); node != nullptr; node = node->next) {
        n++;
        if (node->key == key) {
            break;
        }
    }
    return n;
}

/** One of 1,024 different titles that all have the same hash: "Aa" and "BB" count the same. */
static std::string unlucky_title(int i) {
    std::string s;
    for (int bit = 0; bit < 10; bit++) {
        s += (i >> bit) % 2 == 0 ? "Aa" : "BB";
    }
    return s;
}

int main() {
    std::cout << "Looking along every shelf\n";
    std::cout << "  1,000 books in the order they arrived: finding one takes 500.5 comparisons on average\n";
    std::cout << "  sorting them helps, but then every new book has to be squeezed into its place\n";

    std::cout << "\nA sum that names the shelf\n";
    Library library;
    std::cout << "  \"Emma\": E is 69, m is 109, m is 109, a is 97\n";
    std::cout << "  ((69 x 31 + 109) x 31 + 109) x 31 + 97 = " << hash_of(std::string("Emma")) << '\n';
    std::cout << "  divided by 8 shelves, the remainder is " << library.bucket_of("Emma") << ": Emma goes on shelf "
              << library.bucket_of("Emma") << '\n';
    for (int i = 0; i < 5; i++) {
        library.put(BOOKS[i][0], BOOKS[i][1]);
    }
    std::cout << "  five books, each on the shelf its title gives:\n";
    show(library);

    std::cout << "\nTwo books, one shelf\n";
    library.put(BOOKS[5][0], BOOKS[5][1]);
    std::cout << "  Ivanhoe gives shelf " << library.bucket_of("Ivanhoe") << " too, so the two make a chain:\n";
    show(library);
    std::cout << "  get(Emma) = " << *library.get("Emma") << ": " << comparisons(library, "Emma")
              << " comparisons, one call for each, because Ivanhoe is looked at first\n";
    std::cout << "  get(Walden) finds " << (library.get("Walden") == nullptr ? "nothing" : "a book") << ": "
              << comparisons(library, "Walden") << " comparisons, because its shelf is empty\n";

    std::cout << "\nMore shelves\n";
    int before = library.size();
    library.put(BOOKS[6][0], BOOKS[6][1]);
    std::cout << "  a seventh book would be more than 3 for every 4 shelves, so there are now " << library.capacity() << " shelves\n";
    std::cout << "  every title is divided by 16 instead of 8, and " << before << " books are put in place again:\n";
    show(library);
    std::cout << "  Emma and Ivanhoe are no longer together\n";

    std::cout << "\nChanged and taken away\n";
    library.put("Emma", "Jane Austen");
    std::cout << "  put(Emma, Jane Austen) replaces the old value, and there are still " << library.size() << " books\n";
    library.remove("Dracula");
    std::cout << "  remove(Dracula) leaves " << library.size() << '\n';
    std::cout << "  get(Dracula) finds " << (library.get("Dracula") == nullptr ? "nothing" : "a book") << '\n';

    std::cout << "\nAny key with a hash\n";
    ChainedHashTable<Edition, std::string> editions;
    editions.put({"Emma", 1815}, "basement");
    editions.put({"Emma", 1996}, "front desk");
    std::cout << "  ChainedHashTable<Edition, std::string>: where is the 1815 Emma? " << *editions.get({"Emma", 1815}) << '\n';
    std::cout << "  Edition has its own hash_of and ==, and both use the title and the year\n";
    std::cout << "  if they disagreed, equal keys could be sent to different shelves\n";

    std::cout << "\nGood days and bad days\n";
    Library spread, piled;
    static long fair[1000], unlucky[1024];
    for (int i = 0; i < 1000; i++) {
        spread.put("book " + std::to_string(i), "someone");
    }
    for (int i = 0; i < 1024; i++) {
        piled.put(unlucky_title(i), "someone");
    }
    long deepest = 0;
    for (int i = 0; i < 1000; i++) {
        fair[i] = comparisons(spread, "book " + std::to_string(i));
        deepest = fair[i] > deepest ? fair[i] : deepest;
    }
    for (int i = 0; i < 1024; i++) {
        unlucky[i] = comparisons(piled, unlucky_title(i));
    }
    print_costs("get among 1,000 ordinary titles", fair, 1000, "comparisons");
    print_costs("get among 1,024 titles chosen to have one hash", unlucky, 1024, "comparisons");
    std::cout << "  \"Aa\" and \"BB\" have the same hash, so any mixture of them does too: one chain of 1,024\n";
    std::cout << "  get, put and remove: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely\n";
    std::cout << "  call stack: one call for each node, so " << deepest << " deep in the fair table and 1,024 in the unlucky one\n";
    std::cout << "  space: O(n), with " << spread.capacity() << " shelves for 1,000 books\n";
    std::cout << "  already in C++: std::unordered_map, which chains as well\n";
    return 0;
}
