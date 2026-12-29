/** Follows a reader who looks for phrases in a book, wherever they begin. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "mixed.hpp"
#include "suffix_array.hpp"

static const char *const WORDS[] = {"sea", "sun", "sand", "ship", "shell", "shark", "storm", "salt"};

/** A book of 1,000 words about the sea, with one treasure in it. */
static std::string make_book() {
    static int order[1000];
    mixed_order(order, 1000);
    std::string text;
    for (int i = 0; i < 1000; i++) {
        text += i == 777 ? "treasure" : WORDS[order[i] % 8];
        text += ' ';
    }
    return text;
}

/** The looks of one search by halves: until the first ending with the phrase, or until the first one behind them. */
static int looks(const SuffixArray &endings, const std::string &phrase, bool after) {
    int low = 0, high = endings.size(), n = 0;
    for (; low < high; n++) {
        int middle = (low + high) / 2;
        std::string beginning = endings.ending(middle).substr(0, phrase.size());
        if (beginning < phrase || (after && beginning == phrase)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return n;
}

/** To know where a phrase is and how often, both ends of its row are looked for. */
static int looks_to_find(const SuffixArray &endings, const std::string &phrase) {
    return looks(endings, phrase, false) + looks(endings, phrase, true);
}

int main() {
    std::cout << "A phrase can begin anywhere\n";
    std::cout << "  a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word\n";
    std::cout << "  without help, the whole book has to be read, for every phrase again\n";

    std::cout << "\nAll endings of a text\n";
    const std::string text = "banana";
    std::cout << "  take the text " << text << "; it has " << text.size() << " endings, one from each letter on:\n";
    for (size_t i = 0; i < text.size(); i++) {
        std::cout << "    " << i << ' ' << text.substr(i) << '\n';
    }
    std::cout << "  every phrase in the text is the beginning of one of them\n";

    std::cout << "\nSorted as in a dictionary\n";
    SuffixArray endings(text);
    for (int rank = 0; rank < endings.size(); rank++) {
        std::cout << "    " << endings.start(rank) << ' ' << endings.ending(rank) << '\n';
    }
    std::cout << "  only the numbers are stored, not the endings:";
    for (int rank = 0; rank < endings.size(); rank++) {
        std::cout << ' ' << endings.start(rank);
    }

    std::cout << "\n\nFinding a phrase\n";
    int first = endings.first("an");
    std::cout << "  where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary\n";
    std::cout << "  all endings that begin with it stand together: it is at " << endings.start(first) << " and " << endings.start(first + 1)
              << ", after " << looks_to_find(endings, "an") << " looks\n";
    std::cout << "  nan is there " << endings.count("nan") << " time, and nab " << endings.count("nab") << " times\n";

    std::cout << "\nWhat is there twice\n";
    std::cout << "  endings that begin alike are neighbours, so compare each one with the next\n";
    std::cout << "  the longest phrase that is there twice: " << endings.longest_repeated() << '\n';

    std::cout << "\nGood days and bad days\n";
    const std::string book = make_book();
    SuffixArray big(book);
    int place = big.start(big.first("treasure"));
    std::cout << "  a book with " << book.size() << " letters: treasure is at " << place << ", after " << looks_to_find(big, "treasure")
              << " looks, and reading up to it takes " << place << '\n';
    static long costs[1000];
    for (size_t i = 0; i < 1000; i++) {
        costs[i] = looks_to_find(big, book.substr(4 * i, 20));
    }
    print_costs("1,000 other phrases of 20 letters", costs, 1000, "looks");
    std::cout << "  count and first: O(m log n), for a phrase of m letters in a text of n, at best and at worst\n";
    std::cout << "  to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike\n";
    std::cout << "  space: O(n), one number for each letter of the text\n";
    std::cout << "  the price: when the text changes, the endings have to be sorted again\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
