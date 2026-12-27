/** Follows a bank that is asked for every payment between two days of the year. */
#include <iostream>
#include <string>

#include "b_plus_tree.hpp"
#include "costs.hpp"

using Payments = BPlusTree<int, std::string>;

/** A day of the year: a type of our own, ordered by month and then by day. */
struct Day {
    int month = 1;
    int day = 1;
};

static bool operator<(const Day &a, const Day &b) {
    return a.month != b.month ? a.month < b.month : a.day < b.day;
}

static void add_up(const Day &, const int &amount, void *total) {
    *static_cast<int *>(total) += amount;
}

/** Writes a page of entries as [its days], and a page of signposts as (page signpost page ...). */
static void shape(const Payments::Node *node) {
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

static void show(const char *label, const Payments &tree) {
    std::cout << "  " << label;
    shape(tree.root());
    std::cout << '\n';
}

static void print(const int &day, const std::string &payment, void *comma) {
    const char *&before = *static_cast<const char **>(comma);
    std::cout << before << day << ' ' << payment;
    before = ", ";
}

static void show_range(const char *label, const Payments &tree, int from, int to) {
    const char *comma = "";
    std::cout << "  " << label;
    tree.range(from, to, print, &comma);
    std::cout << '\n';
}

/** The pages a range opens: one in each row down to the first day, and then along the lowest row past the last. */
static int opened(const Payments &tree, int from, int to) {
    int n = 1;
    const Payments::Node *node = tree.root();
    while (!node->leaf) {
        int i = 0;
        while (i < node->count && node->keys[i] <= from) {
            i++;
        }
        node = node->below[i];
        n++;
    }
    while (node->next != nullptr && (node->count == 0 || node->keys[node->count - 1] <= to)) {
        node = node->next;
        n++;
    }
    return n;
}

static void skip(const int &, const std::string &, void *) {
}

int main() {
    std::cout << "Everything from this day to that day\n";
    std::cout << "  a bank keeps every payment under its day of the year, 1 to 365\n";
    std::cout << "  people rarely ask for one payment; they ask for all of them between two days\n";
    std::cout << "  so finding the first one must be quick, and so must going on to the next, and the next\n";

    std::cout << "\nPages, and signposts to pages\n";
    Payments tree(3);
    tree.put(12, "books");
    tree.put(5, "rent");
    tree.put(20, "shoes");
    show("our pages are small, with room for 3 payments: ", tree);
    tree.put(33, "bread");
    show("day 33 does not fit, so the page is split: ", tree);
    std::cout << "  the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right\n";
    std::cout << "  the payment of day 12 is still below, with all the others\n";

    std::cout << "\nMore payments\n";
    tree.put(36, "rent");
    tree.put(41, "train");
    tree.put(48, "lamp");
    tree.put(54, "soap");
    tree.put(64, "rent");
    tree.put(70, "chair");
    show("", tree);
    std::cout << "  every payment is in the lowest row, and each page there points to the page after it\n";

    std::cout << "\nOne day\n";
    std::cout << "  get(41) finds " << *tree.get(41) << ", after opening " << tree.height() << " pages, one in each row\n";
    std::cout << "  get(42) finds " << (tree.get(42) == nullptr ? "nothing" : "something") << '\n';

    std::cout << "\nFrom day 30 to day 60\n";
    show_range("", tree, 30, 60);
    std::cout << "  " << opened(tree, 30, 60) << " pages opened: " << tree.height() << " on the way down, and the others by reading on to the next page\n";

    std::cout << "\nA payment taken back\n";
    tree.remove(36);
    show("without 36: ", tree);
    tree.remove(41);
    tree.remove(48);
    show("without 41 and 48: ", tree);
    std::cout << "  a signpost may keep a day that is gone, because it still points the right way\n";
    show_range("from 1 to 365: ", tree, 1, 365);

    std::cout << "\nAny key with an order, and any value\n";
    BPlusTree<Day, int> amounts(3);
    amounts.put({3, 1}, 700);
    amounts.put({2, 14}, 25);
    amounts.put({3, 9}, 60);
    amounts.put({4, 1}, 700);
    int total = 0;
    int payments = amounts.range({3, 1}, {3, 31}, add_up, &total);
    std::cout << "  BPlusTree<Day, int>: " << payments << " payments in March, " << total << " in total\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static long opens[n];
    Payments year(99);
    for (int i = 0; i < n; i++) {
        year.put(i, "p");
    }
    for (int i = 0; i < n; i++) {
        opens[i] = opened(year, i, i - 1);      /* an empty range: only the way down */
    }
    print_costs("1,000 payments, up to 99 on a page, finding one", opens, n, "pages opened");
    std::cout << "  get, put and remove: O(log n) in every case, since the entries are always in the lowest row\n";
    int read = year.range(400, 599, skip, nullptr);
    std::cout << "  reading " << read << " in a row opens " << opened(year, 400, 599) << " pages; finding each one on its own would open " << read * year.height() << '\n';
    std::cout << "  a range of m entries: O(log n + m)\n";
    std::cout << "  call stack: one call for each row, " << year.height() << " deep here, so it cannot overflow\n";
    std::cout << "  space: O(n) for the entries, and a few signposts more\n";
    std::cout << "  already in C++: std::map with lower_bound answers the same question; most databases use B+ trees for it\n";
    return 0;
}
