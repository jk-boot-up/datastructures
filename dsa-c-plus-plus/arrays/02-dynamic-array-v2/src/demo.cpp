/** Follows a music playlist from its first song to a long one: it grows, is searched, reordered and shortened. */
#include <iostream>

#include "child.hpp"
#include "costs.hpp"
#include "dynamic_array.hpp"

static const std::string SONGS[] = {"Sunrise", "Rainfall", "Midnight", "Harbour", "Lanterns", "Fireflies"};

static void show(const char *label, const DynamicArray &a) {
    std::cout << "  " << label;
    a.traverse(std::cout);
    std::cout << '\n';
}

/** Appends a million songs: every resize copies one song per call. */
static void append_a_million() {
    DynamicArray big;
    for (int i = 0; i < 1000000; i++) {
        big.append("x");
    }
}

int main() {
    std::cout << "A playlist with a fixed length\n";
    std::cout << "  a plain array of 4 songs is full after 4, and the fifth has nowhere to go\n";
    std::cout << "  room for 10,000 songs would nearly always be empty\n";

    std::cout << "\nSongs are added\n";
    DynamicArray playlist;
    std::cout << "  a new playlist: size " << playlist.size() << ", capacity " << playlist.capacity() << '\n';
    for (int i = 0; i < 4; i++) {
        playlist.append(SONGS[i]);
    }
    show("four songs: ", playlist);
    std::cout << "  size " << playlist.size() << ", capacity " << playlist.capacity() << ": full\n";

    std::cout << "\nThe fifth song\n";
    int before = playlist.size();
    playlist.append(SONGS[4]);
    std::cout << "  append(Lanterns): a new array of " << playlist.capacity() << ", " << before << " songs copied, 1 written\n";
    playlist.append(SONGS[5]);
    std::cout << "  append(Fireflies): capacity still " << playlist.capacity() << ", so nothing is copied\n";

    std::cout << "\nFinding and moving songs\n";
    int at = playlist.linear_search(SONGS[3]);
    std::cout << "  linear_search(Harbour) = " << at << ": " << at + 1 << " comparisons\n";
    auto moved = playlist.delete_at(at);
    std::cout << "  delete_at(" << at << ") = " << moved << ": " << playlist.size() - at << " shifts left\n";
    playlist.insert_at(0, moved);
    std::cout << "  insert_at(0): " << playlist.size() - 1 << " shifts right\n";
    show("", playlist);

    std::cout << "\nSongs are taken off\n";
    before = playlist.capacity();
    while (playlist.capacity() == before) {
        playlist.delete_at_end();
    }
    std::cout << "  down to " << playlist.size() << " songs in " << before << " places: only a quarter full, so the array halves to "
              << playlist.capacity() << '\n';
    while (!playlist.is_empty()) {
        playlist.delete_at_end();
    }
    try {
        playlist.delete_at_end();
    } catch (const std::underflow_error &e) {
        std::cout << "  delete_at_end() on an empty playlist: " << e.what() << '\n';
    }

    std::cout << "\nHow deep the calls go\n";
    std::cout << "  copying one song per call works for a playlist; for 1,000,000 songs " << run_in_child(append_a_million) << '\n';
    std::cout << "  each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1025;
    long cost[n], looks[n];
    DynamicArray big;
    for (int i = 0; i < n; i++) {
        cost[i] = 1 + (big.size() == big.capacity() ? big.size() : 0);     /* the write, and any copies */
        big.append(std::to_string(i));
    }
    for (int i = 0; i < n; i++) {
        looks[i] = big.linear_search(std::to_string(i)) + 1;
    }
    print_costs("append, 1,025 times", cost, n, "copies and writes");
    std::cout << "  the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised\n";
    print_costs("search", looks, n, "comparisons");
    std::cout << "  insert or delete at the beginning: every song shifts, O(n); at the end: none\n";
    std::cout << "  space: O(n), with " << big.size() << " songs in " << big.capacity()
              << " places just after doubling: the most waste there is while growing\n";
    std::cout << "  already in C++: std::vector\n";
    return 0;
}
