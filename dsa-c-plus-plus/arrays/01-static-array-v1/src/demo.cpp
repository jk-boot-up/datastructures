/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <iostream>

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

int main() {
    StaticArray a(10);
    fill_week(a);
    std::cout << "A week in seven variables\n";
    std::cout << "  mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20\n";
    std::cout << "  the hottest day needs 6 comparisons written out by hand, and a month 31 variables\n";

    std::cout << "\nThe same week in one array\n";
    show("", a);
    std::cout << "  capacity " << a.capacity() << ", n = " << a.size() << ", " << a.capacity() * sizeof(int) << " bytes in one block\n";
    std::cout << "  arr[3] is at base + 3 x " << sizeof(int) << " = base + " << 3 * sizeof(int) << ": computed, not searched; "
              << a.get(3) << " C\n";

    std::cout << "\nWhich day was the hottest?\n";
    int max = a.find_max();
    std::cout << "  find_max() = index " << max << ", " << a.get(max) << " C" << ", after " << a.size() - 1 << " comparisons\n";

    std::cout << "\nWhich day was 24 degrees?\n";
    int at = a.linear_search(24);
    std::cout << "  linear search: index " << at << " after " << at + 1 << " comparisons\n";
    StaticArray sorted(10);
    for (int celsius : {19, 20, 21, 23, 24, 25, 26}) {
        sorted.insert_at(sorted.size(), celsius);
    }
    show("a sorted copy: ", sorted);
    int found = sorted.binary_search(24);
    std::cout << "  binary search: index " << found << " after " << halvings_to(found, 7)
              << " comparisons, because each one halves what is left\n";

    std::cout << "\nA reading left out, and a reading that was wrong\n";
    a.insert_at(2, 18);
    std::cout << "  insert_at(2) shifts " << a.size() - 1 - 2 << "" << '\n';
    show("", a);
    a.delete_at(0);
    std::cout << "  delete_at(0) shifts " << a.size() << "" << '\n';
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
    std::cout << "  extra space: O(1); the array itself is O(capacity)\n";
    std::cout << "  already in C++: std::array, whose capacity is part of its type\n";
    return 0;
}
