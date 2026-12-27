/** Follows a library that shares its books among its branches, on the day a new branch opens. */
#include <initializer_list>
#include <iostream>

#include "costs.hpp"
#include "hash_ring.hpp"

static const int BOOKS = 1000;

/** A library branch: a node type of our own. Its hash and == use only the name, which never changes. */
struct Branch {
    std::string name;
    int shelves = 50;

    Branch() = default;

    Branch(const char *n) : name(n) {
    }

    bool operator==(const Branch &other) const {
        return name == other.name;
    }
};

static unsigned hash_of(const Branch &b) {
    return hash_of(b.name);
}

static std::ostream &operator<<(std::ostream &out, const Branch &b) {
    return out << b.name;
}

using Ring = HashRing<Branch, std::string>;

static std::string book(int i) {
    return "book " + std::to_string(i);
}

/** Notes which branch has each of the 1,000 books. */
static void owners(const Ring &ring, Branch *owner) {
    for (int i = 0; i < BOOKS; i++) {
        owner[i] = ring.node_for(book(i));
    }
}

static void shares(const Branch *owner, std::initializer_list<const char *> names) {
    const char *comma = "";
    for (const char *name : names) {
        int n = 0;
        for (int i = 0; i < BOOKS; i++) {
            n += owner[i] == Branch(name);
        }
        std::cout << comma << name << ' ' << n;
        comma = ", ";
    }
}

static int moved(const Branch *before, const Branch *after) {
    int n = 0;
    for (int i = 0; i < BOOKS; i++) {
        n += !(before[i] == after[i]);
    }
    return n;
}

static unsigned long long degrees(unsigned position) {
    return position * 360ull >> 32;
}

/** Repeats the binary search from outside, and counts the points it is compared with. */
static int comparisons(const Ring &ring, unsigned position) {
    int low = 0, high = ring.size(), n = 0;
    while (low < high) {
        int mid = low + (high - low) / 2;
        n++;
        if (ring.point(mid).position < position) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return n;
}

int main() {
    std::cout << "One branch more, and every book moves\n";
    int by_remainder = 0;
    for (int i = 0; i < BOOKS; i++) {
        unsigned position = position_of(hash_of(book(i)));
        by_remainder += position % 3 != position % 4;
    }
    std::cout << "  1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch\n";
    std::cout << "  a fourth branch opens, so now it is divided by 4, and " << by_remainder << " of the 1,000 books have to move\n";

    std::cout << "\nBranches and books on one circle\n";
    static Branch before[BOOKS], after[BOOKS], last[BOOKS];
    Ring small(1), ring(100);
    for (const char *name : {"North", "East", "West"}) {
        small.add(name);
        ring.add(name);
    }
    for (int i = 0; i < small.size(); i++) {
        std::cout << "  " << small.point(i).node << " is at " << degrees(small.point(i).position) << " degrees\n";
    }
    for (const std::string title : {"Emma", "Persuasion", "Dubliners"}) {
        std::cout << "  " << title << " is at " << degrees(position_of(hash_of(title))) << " degrees, and goes round to "
                  << small.node_for(title) << '\n';
    }

    std::cout << "\nFair shares\n";
    owners(small, before);
    std::cout << "  with 1 point each: ";
    shares(before, {"North", "East", "West"});
    std::cout << " books, because the gaps are not equal\n";
    owners(ring, before);
    std::cout << "  with 100 points each: ";
    shares(before, {"North", "East", "West"});
    std::cout << ", because many gaps even out\n";

    std::cout << "\nThe fourth branch opens\n";
    ring.add("South");
    owners(ring, after);
    std::cout << "  ";
    shares(after, {"North", "East", "West", "South"});
    std::cout << "\n  " << moved(before, after) << " books move, all of them to South; every other book stays where it was\n";

    std::cout << "\nA branch closes\n";
    ring.remove("East");
    owners(ring, last);
    std::cout << "  ";
    shares(last, {"North", "West", "South"});
    std::cout << "\n  " << moved(after, last) << " books move: exactly the ones East had\n";

    std::cout << "\nAny node, any key\n";
    HashRing<int, int> machines(100);
    machines.add(1);
    machines.add(2);
    std::cout << "  HashRing<int, int>, from a customer's number to a machine: customer 5001 is on machine " << machines.node_for(5001) << '\n';
    std::cout << "  a branch is found by its name alone, so changing its shelves does not move its books\n";

    std::cout << "\nGood days and bad days\n";
    static long costs[BOOKS];
    for (int i = 0; i < BOOKS; i++) {
        costs[i] = comparisons(ring, position_of(hash_of(book(i))));
    }
    std::cout << "  the ring has " << ring.size() << " points\n";
    print_costs("finding a book's branch", costs, BOOKS, "comparisons");
    std::cout << "  that is O(log p) for p points, in the best, average and worst case alike\n";
    std::cout << "  call stack: one call for each comparison and one more to stop, because every call halves what is left\n";
    std::cout << "  opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all\n";
    std::cout << "  space: O(p); more points mean fairer shares and a bigger array\n";
    std::cout << "  already in C++: nothing; std::map and its lower_bound can hold the points\n";
    return 0;
}
