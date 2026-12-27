/** Follows someone looking through holiday photos: next, previous, and deleting the bad ones. */
#include <iostream>

#include "child.hpp"
#include "costs.hpp"
#include "doubly_linked_list.hpp"

/** One photo: a type of our own, to show that the list holds any type. */
struct Photo {
    std::string name;
    int megabytes = 0;

    bool operator==(const Photo &) const = default;
};

static std::ostream &operator<<(std::ostream &out, const Photo &p) {
    return out << p.name << " (" << p.megabytes << "MB)";
}

static Photo photo(const char *name, int megabytes) {
    return {name, megabytes};
}

template <typename T>
static void show(const char *label, const DoublyLinkedList<T> &list) {
    std::cout << "  " << label;
    list.display(std::cout);
    std::cout << '\n';
}

static void count_a_million() {
    DoublyLinkedList<int> big;
    for (int i = 0; i < 1000000; i++) {
        big.insert_at_end(i);
    }
    big.count();
}

int main() {
    std::cout << "A viewer that can only go forwards\n";
    std::cout << "  beach, harbour, blurry, sunset: next is one step\n";
    std::cout << "  with next pointers only, previous means walking again from the first photo\n";

    std::cout << "\nA pointer each way\n";
    DoublyLinkedList<Photo> album;
    album.insert_at_end(photo("beach", 4));
    album.insert_at_end(photo("harbour", 5));
    album.insert_at_end(photo("blurry", 3));
    album.insert_at_end(photo("sunset", 6));
    show("", album);
    const auto *shown = album.first();
    std::cout << "  showing " << shown->data;
    shown = shown->next;
    std::cout << "; next is " << shown->data;
    shown = shown->prev;
    std::cout << "; previous is " << shown->data << " again: 1 step each\n";
    std::cout << "  from the last photo back: ";
    album.display_backward(std::cout);
    std::cout << '\n';

    std::cout << "\nThe bad photo goes\n";
    album.delete_by_key(photo("blurry", 3));
    show("harbour and sunset now point at each other: ", album);
    std::cout << "  delete_at_end() = " << album.delete_at_end() << ": 1 step, because tail knows the node before it\n";

    std::cout << "\nPhotos added anywhere\n";
    album.insert_at_beginning(photo("airport", 2));
    album.insert_at_position(2, photo("lunch", 1));
    show("airport first, lunch at position 2: ", album);
    std::cout << "  search(lunch) = " << album.search(photo("lunch", 1)) << ", search(blurry) = "
              << album.search(photo("blurry", 3)) << '\n';
    album.reverse();
    show("newest first, with every pair of pointers swapped: ", album);

    std::cout << "\nThe last photo\n";
    while (album.first() != album.last()) {
        album.delete_at_beginning();
    }
    show("one photo is both head and tail: ", album);
    album.delete_at_end();
    try {
        album.delete_at_end();
    } catch (const std::underflow_error &e) {
        std::cout << "  delete_at_end() on an empty album: " << e.what() << '\n';
    }

    std::cout << "\nHow deep the calls go\n";
    std::cout << "  a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none\n";
    std::cout << "  counting a list of 1,000,000: " << run_in_child(count_a_million) << '\n';

    std::cout << "\nOne list, any type\n";
    DoublyLinkedList<int> sizes;
    for (int mb : {4, 5, 6}) {
        sizes.insert_at_end(mb);
    }
    show("DoublyLinkedList<int> for the sizes: ", sizes);

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    DoublyLinkedList<int> big;
    for (int i = 0; i < n; i++) {
        big.insert_at_end(i);
    }
    long looks[n];
    for (int i = 0; i < n; i++) {
        looks[i] = big.search(i) + 1;
    }
    std::cout << "  insert or delete at either end: 1 step in the best, average and worst case\n";
    print_costs("search, and delete by key, among 1,000", looks, n, "nodes");
    std::cout << "  space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk\n";
    std::cout << "  already in C++: std::list\n";
    return 0;
}
