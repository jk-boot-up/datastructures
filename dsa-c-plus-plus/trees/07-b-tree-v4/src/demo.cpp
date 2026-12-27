/** Follows a library catalogue: cards in drawers, and as few drawers to open as possible. */
#include <iostream>
#include <string>

#include "b_tree.hpp"
#include "costs.hpp"

using Catalogue = BTree<int>;

/** A book's number and title: a type of our own, ordered by the number. */
struct Book {
    int number = 0;
    std::string title;
};

static bool operator<(const Book &a, const Book &b) {
    return a.number < b.number;
}

static void print(const Book &book, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << book.number << ' ' << book.title;
    before = ", ";
}

/** Writes a drawer as [its cards], and one with drawers below it as (drawer card drawer ...). */
static void shape(const Catalogue::Node *node) {
    std::cout << (node->leaf ? '[' : '(');
    for (int i = 0; i <= node->count; i++) {
        if (!node->leaf) {
            shape(node->below[i]);
            std::cout << (i < node->count ? " " : "");
        }
        if (i < node->count) {
            std::cout << node->keys[i] << (node->leaf && i == node->count - 1 ? "" : " ");
        }
    }
    std::cout << (node->leaf ? ']' : ')');
}

static void show(const char *label, const Catalogue &tree) {
    std::cout << "  " << label;
    shape(tree.root());
    std::cout << '\n';
}

/** The drawers a search opens: one in each row, until the card is found or the lowest row is reached. */
static int opened(const Catalogue &tree, int card) {
    const Catalogue::Node *node = tree.root();
    for (int n = 1;; n++) {
        int i = 0;
        while (i < node->count && node->keys[i] < card) {
            i++;
        }
        if (node->leaf || (i < node->count && node->keys[i] == card)) {
            return n;
        }
        node = node->below[i];
    }
}

static void costs(const char *what, int most) {
    const int n = 1000;
    static long opens[n];
    Catalogue tree(most);
    for (int i = 0; i < n; i++) {
        tree.insert(i);
    }
    for (int i = 0; i < n; i++) {
        opens[i] = opened(tree, i);
    }
    print_costs(what, opens, n, "drawers opened");
    std::cout << "    call stack: one call for each row, " << tree.height() << " deep at most\n";
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "A room full of drawers\n";
    std::cout << "  a library has a card for every book, in order of the book's number, in drawers along the walls\n";
    std::cout << "  walking to a drawer takes long; looking through the cards in an open one is quick\n";
    std::cout << "  a search tree with one card in each drawer means ten walks to find one card in 1,000\n";
    std::cout << "  so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it\n";

    std::cout << "\nThe first drawer\n";
    Catalogue tree(3);
    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    show("our drawers are small, with room for 3 cards: ", tree);

    std::cout << "\nA full drawer is split\n";
    tree.insert(40);
    std::cout << "  card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer\n";
    show("", tree);
    std::cout << "  the top drawer now says: below 20, open the left one; above 20, the right one\n";

    std::cout << "\nThe catalogue grows at the top\n";
    for (int card = 50; card <= 100; card += 10) {
        tree.insert(card);
        std::cout << "  " << card << ": ";
        shape(tree.root());
        std::cout << '\n';
    }
    std::cout << "  a new row only ever appears at the top, so all the lowest drawers are equally far away\n";

    std::cout << "\nFinding a card\n";
    std::cout << "  contains(70) = " << tree.contains(70) << " after opening " << opened(tree, 70) << " drawers\n";
    std::cout << "  contains(75) = " << tree.contains(75) << " after opening " << opened(tree, 75) << ": below that there is nothing\n";

    std::cout << "\nCards taken out\n";
    tree.remove(90);
    show("without 90: ", tree);
    tree.remove(10);
    show("without 10 its drawer would be empty, so it is joined with the next one: ", tree);
    tree.remove(80);
    show("without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: ", tree);

    std::cout << "\nAny key with an order\n";
    BTree<Book> books(3);
    books.insert({813, "Emma"});
    books.insert({510, "Counting"});
    books.insert({790, "Chess"});
    books.insert({641, "Soups"});
    const char *comma = "";
    std::cout << "  BTree<Book>, ordered by number: ";
    books.in_order(print, &comma);
    std::cout << '\n';

    std::cout << "\nGood days and bad days\n";
    costs("1,000 cards that arrived in order, up to 3 in a drawer", 3);
    costs("1,000 cards that arrived in order, up to 99 in a drawer", 99);
    std::cout << "  about as many cards are compared, but far fewer drawers are opened\n";
    std::cout << "  a million cards, up to 99 in a drawer, never need more than 4 drawers\n";
    std::cout << "  contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in\n";
    std::cout << "  space: O(n), and every drawer but the top one is always about half full or more\n";
    std::cout << "  already in C++: nothing; databases and file systems are where B-trees live\n";
    return 0;
}
