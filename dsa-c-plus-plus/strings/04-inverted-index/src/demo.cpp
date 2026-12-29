/** Follows a program that makes the index at the back of a small cookbook. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "inverted_index.hpp"
#include "mixed.hpp"

static void print_pages(const int *pages, int n) {
    for (int i = 0; i < n; i++) {
        std::cout << (i > 0 ? ", " : "") << pages[i];
    }
    std::cout << (n == 0 ? "none" : "");
}

static void print_pages(const InvertedIndex &index, const char *word) {
    const InvertedIndex::Entry *entry = index.find(word);
    print_pages(entry->pages, entry->count);
}

static void print_both(const InvertedIndex &index, const char *word, const char *other) {
    int found[10];
    print_pages(found, index.pages_with_both(word, other, found));
}

/** The steps through two lists side by side, until one of them ends. */
static int steps_through_both(const InvertedIndex &index, const std::string &word, const std::string &other) {
    const InvertedIndex::Entry *a = index.find(word), *b = index.find(other);
    int steps = 0;
    for (int i = 0, k = 0; i < a->count && k < b->count; steps++) {
        int difference = a->pages[i] - b->pages[k];
        i += difference <= 0;
        k += difference >= 0;
    }
    return steps;
}

/** A made-up word for each number below 1,000: 407 is "eah". */
static std::string word(int n) {
    return {static_cast<char>('a' + n / 100), static_cast<char>('a' + n / 10 % 10), static_cast<char>('a' + n % 10)};
}

int main() {
    std::cout << "A cookbook without an index\n";
    InvertedIndex index;
    for (const char *page : {"Apple pie with cream", "Pear and apple salad", "Pear pie", "Cream of tomato soup", "Apple soup with cream"}) {
        std::cout << "  page " << index.add_page(page) << ": " << page << '\n';
    }
    std::cout << "  I have apples; what can I cook? without help, I have to read the whole book\n";

    std::cout << "\nThe index at the back\n";
    std::cout << "  so go through the book once, and write down for each word on which pages it is\n";
    const InvertedIndex::Entry *all[20];
    index.sorted(all);
    for (int i = 0; i < index.words(); i++) {
        std::cout << "    " << all[i]->word << ' ';
        print_pages(all[i]->pages, all[i]->count);
        std::cout << '\n';
    }
    std::cout << "  a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted\n";

    std::cout << "\nLooking up a word\n";
    std::cout << "  apple is on the pages ";
    print_pages(index, "apple");
    std::cout << "\n  banana? " << (index.find("banana") == nullptr ? "it is nowhere in the book" : "yes") << '\n';
    std::cout << "  the words are in a hash table, so the right one is found at once\n";

    std::cout << "\nTwo words at once\n";
    std::cout << "  apples and cream: apple ";
    print_pages(index, "apple");
    std::cout << " and cream ";
    print_pages(index, "cream");
    std::cout << "\n  walk through both lists side by side, and always go on where the page is smaller\n";
    std::cout << "  both words are on the pages ";
    print_both(index, "apple", "cream");
    std::cout << ", found in " << steps_through_both(index, "apple", "cream") << " steps\n  pears and cream: ";
    print_both(index, "pear", "cream");

    std::cout << "\n\nOne more page\n";
    index.add_page("Pear cake with cream, cream, and more cream");
    std::cout << "  page 6 is about pear cake with cream, cream, and more cream\n";
    std::cout << "  6 goes to the end of each list, and only once: cream ";
    print_pages(index, "cream");
    std::cout << "\n  pears and cream: ";
    print_both(index, "pear", "cream");

    std::cout << "\n\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long costs[n];
    mixed_order(order, n);
    InvertedIndex library;
    for (int p = 0; p < n; p++) {
        std::string page;
        for (int k = 0; k < 100; k++) {
            page += word(order[(7 * p + 131 * k + k * k) % n]) + ' ';
        }
        library.add_page(page);
    }
    std::cout << "  a book with 1,000 pages and 100,000 words, " << library.words() << " of them different\n";
    int found = 0;
    for (int b = 0; b < library.bucket_count(); b++) {
        long looks = 0;                         /* a word is found after all those before it in its bucket */
        for (const InvertedIndex::Entry *e = library.bucket(b); e != nullptr; e = e->next) {
            costs[found++] = ++looks;
        }
    }
    print_costs("each word looked up once", costs, n, "looks, and reading the book takes 100,000");
    for (int i = 0; i < n; i++) {
        costs[i] = steps_through_both(library, word(i), word((i + 1) % n));
    }
    print_costs("pages with two words", costs, n, "steps");
    std::cout << "  find: best and average O(1), worst O(w) for w words, when all are in the same bucket\n";
    std::cout << "  pages_with_both: O(a + b), for words on a and on b pages; add_page: O(1) on average for each word\n";
    std::cout << "  space: O(p), one number for each word on each page\n";
    std::cout << "  every search engine is built around such an index\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
