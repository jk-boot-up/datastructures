/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <iostream>

#include "child.hpp"
#include "costs.hpp"
#include "static_array.hpp"

static const int WEEK[] = {21, 23, 19, 25, 24, 22, 20};

static void show(const char *label, const StaticArray &a) {
    std::cout << "  " << label;
    a.traverse(std::cout);
    std::cout << '\n';
}

static void fill_week(StaticArray &a) {
    for (int i = 0; i < 7; i++) {
        a.insert_at(i, WEEK[i]);
    }
}

/** The comparisons binary search makes to find position at among n: count the halvings. */
static int halvings_to(int at, int n) {
    int low = 0, high = n - 1, looks = 1;
    while (low + (high - low) / 2 != at) {
        int mid = low + (high - low) / 2;
        if (mid < at) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
        looks++;
    }
    return looks;
}

static void search_a_million() {
    StaticArray big(1000000);
    for (int i = 0; i < 1000000; i++) {
        big.insert_at(i, i);
    }
    big.linear_search(-1);
}

int main() {
    StaticArray a(10);
    fill_week(a);
    std::cout << "The total, one day at a time\n";
    show("", a);
    std::cout << "  sum(from Monday) = " << WEEK[0] << " + sum(from Tuesday), and so on until no days are left: 0\n";
    std::cout << "  sum() = " << a.sum() << ", with " << a.size() + 1 << " calls waiting on the call stack at the deepest point\n";

    std::cout << "\nWhich day was the hottest?\n";
    int max = a.find_max();
    std::cout << "  find_max() = index " << max << ", " << a.get(max) << " C" << ", after " << a.size() - 1 << " comparisons\n";

    std::cout << "\nWhich day was 24 degrees?\n";
    int at = a.linear_search(24);
    std::cout << "  linear search: index " << at << " after " << at + 1 << " comparisons\n";
    StaticArray sorted(10);
    for (int celsius : {19, 20, 21, 22, 23, 24, 25}) {
        sorted.insert_at(sorted.size(), celsius);
    }
    show("a sorted copy: ", sorted);
    int found = sorted.binary_search(24);
    std::cout << "  binary search: index " << found << " after " << halvings_to(found, 7)
              << " comparisons, because each one halves what is left\n";

    std::cout << "\nA reading left out, and a reading that was wrong\n";
    a.insert_at(2, 18);
    std::cout << "  insert_at(2) shifts " << a.size() - 1 - 2 << ", one call each" << '\n';
    show("", a);
    a.delete_at(0);
    std::cout << "  delete_at(0) shifts " << a.size() << ", one call each" << '\n';
    show("", a);
    a.reverse();
    std::cout << "  reverse() makes " << a.size() / 2 << " swaps, from the ends inward\n";
    show("", a);

    std::cout << "\nNo room left\n";
    try {
        while (true) {
            a.insert_at(a.size(), 20);
        }
    } catch (const std::overflow_error &e) {
        std::cout << "  insert_at with " << a.size() << " of " << a.capacity() << " in use: " << e.what() << '\n';
    }

    std::cout << "\nA million readings\n";
    std::cout << "  binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times\n";
    std::cout << "  linear search: " << run_in_child(search_a_million) << '\n';
    std::cout << "  a loop does the same search with one variable, so long arrays are walked with loops\n";

    std::cout << "\nGood days and bad days\n";
    long linear[7], binary[7], insert[8], removal[7];
    for (int i = 0; i < 7; i++) {
        linear[i] = i + 1;                  /* found at index i after i + 1 comparisons */
        binary[i] = halvings_to(i, 7);
        removal[i] = 7 - 1 - i;             /* everything after index i shifts */
    }
    for (int pos = 0; pos <= 7; pos++) {
        insert[pos] = 7 - pos;              /* everything from pos onwards shifts */
    }
    print_costs("linear search", linear, 7, "comparisons");
    print_costs("binary search", binary, 7, "comparisons");
    print_costs("insert", insert, 8, "shifts");
    print_costs("delete", removal, 7, "shifts");
    std::cout << "  get and update: 1 step in every case\n";
    std::cout << "  extra space: one call-stack frame for each comparison or shift\n";
    std::cout << "  already in C++: std::array, whose capacity is part of its type\n";
    return 0;
}
