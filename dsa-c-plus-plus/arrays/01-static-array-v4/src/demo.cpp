/** Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. */
#include <iostream>

#include "child.hpp"
#include "costs.hpp"
#include "static_array.hpp"

static const int WEEK[] = {21, 23, 19, 25, 24, 22, 20};
static const char *const DAYS[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

/** One day's temperature: a type of our own, to show that the array holds any type. */
struct Reading {
    std::string day;
    int celsius = 0;

    bool operator==(const Reading &) const = default;
};

/** The colder reading comes first. */
static bool operator<(const Reading &a, const Reading &b) {
    return a.celsius < b.celsius;
}

static std::ostream &operator<<(std::ostream &out, const Reading &r) {
    return out << r.day << ' ' << r.celsius << " C";
}

template <typename T>
static void show(const char *label, const StaticArray<T> &a) {
    std::cout << "  " << label;
    a.traverse(std::cout);
    std::cout << '\n';
}

static void fill_week(StaticArray<Reading> &a) {
    for (int i = 0; i < 7; i++) {
        a.insert_at(i, Reading{DAYS[i], WEEK[i]});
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
    StaticArray<int> big(1000000);
    for (int i = 0; i < 1000000; i++) {
        big.insert_at(i, i);
    }
    big.linear_search(-1);
}

int main() {
    StaticArray<Reading> a(10);
    fill_week(a);
    std::cout << "Numbers that have lost their days\n";
    StaticArray<int> temperatures(10);
    StaticArray<std::string> names(10);
    for (int i = 0; i < 7; i++) {
        temperatures.insert_at(i, WEEK[i]);
        names.insert_at(i, DAYS[i]);
    }
    show("temperatures: ", temperatures);
    show("days, in a second array: ", names);
    std::cout << "  sort or shorten one and forget the other, and every day has the wrong temperature\n";
    std::cout << "  yet both came from one class template: StaticArray<int> and StaticArray<std::string>\n";

    std::cout << "\nOne array of whole readings\n";
    show("", a);
    std::cout << "  get(3) = " << a.get(3) << ": 1 step, day and temperature together\n";
    std::cout << "  putting an int in this array does not compile, so the mistake never runs\n";

    std::cout << "\nWhich day was the hottest?\n";
    int max = a.find_max();
    std::cout << "  find_max() = index " << max << ", " << a.get(max) << "" << ", after " << a.size() - 1 << " comparisons\n";
    std::cout << "  \"hottest\" is decided by the < written for Reading; the array only uses it\n";

    std::cout << "\nWhich day was 24 degrees?\n";
    int at = a.linear_search(Reading{"Fri", 24});
    std::cout << "  linear search: index " << at << " after " << at + 1 << " comparisons\n";
    StaticArray<int> sorted(10);
    for (int celsius : {19, 20, 21, 22, 23, 24, 25}) {
        sorted.insert_at(sorted.size(), celsius);
    }
    show("a sorted copy: ", sorted);
    int found = sorted.binary_search(24);
    std::cout << "  binary search: index " << found << " after " << halvings_to(found, 7)
              << " comparisons, because each one halves what is left\n";

    std::cout << "\nA reading left out, and a reading that was wrong\n";
    a.insert_at(2, Reading{"Wed", 18});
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
            a.insert_at(a.size(), Reading{"new", 20});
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
