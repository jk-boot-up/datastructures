/** Follows eight islands that get more and more bridges. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "disjoint_set.hpp"

using Sea = DisjointSet<std::string>;

enum { ASH, BAY, COVE, DALE, ELM, FERN, GLEN, HILL };

/** An island: a type of our own. */
struct Island {
    std::string name;
    int beaches = 0;
};

static std::ostream &operator<<(std::ostream &out, const Island &island) {
    return out << island.name << " (" << island.beaches << " beaches)";
}

/** Writes an island with the ones right below it in brackets. */
static void shape(const Sea &sea, int top) {
    std::cout << sea.element(top);
    bool open = false;
    for (int i = 0; i < sea.size(); i++) {
        if (i != top && sea.above(i) == top) {
            std::cout << (open ? ' ' : '(');
            open = true;
            shape(sea, i);
        }
    }
    std::cout << (open ? ")" : "");
}

static void show(const char *label, const Sea &sea) {
    std::cout << "  " << label;
    const char *stroke = "";
    for (int i = 0; i < sea.size(); i++) {
        if (sea.above(i) == i) {
            std::cout << stroke;
            shape(sea, i);
            stroke = " | ";
        }
    }
    std::cout << '\n';
}

/** The steps from an element to its top, before a search makes the way shorter. */
static int steps_up(const Sea &sea, int number) {
    int steps = 0;
    for (; sea.above(number) != number; number = sea.above(number)) {
        steps++;
    }
    return steps;
}

int main() {
    std::cout << "Eight islands without a bridge\n";
    Sea sea(8), other(8);
    for (const char *name : {"Ash", "Bay", "Cove", "Dale", "Elm", "Fern", "Glen", "Hill"}) {
        sea.add(name);
        other.add(name);
    }
    show("each island is a group of its own: ", sea);

    std::cout << "\nBridges are built\n";
    sea.join(ASH, BAY);
    show("Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): ", sea);
    sea.join(COVE, DALE);
    sea.join(ASH, COVE);
    show("Cove and Dale, then Ash and Cove: ", sea);
    std::cout << "  only the tops are connected, so for two large groups it is still one step\n";

    std::cout << "\nCan I walk there\n";
    std::cout << "  from Bay to Dale? go up from both: Ash and Ash, so " << (sea.connected(BAY, DALE) ? "yes" : "no") << '\n';
    show("Dale stood below Cove, and now it points straight at Ash: ", sea);
    std::cout << "  from Bay to Elm? go up from both: Ash and Elm, so " << (sea.connected(BAY, ELM) ? "yes" : "no") << '\n';

    std::cout << "\nThe smaller group goes below\n";
    std::cout << "  a bridge from Elm to Bay: Elm is alone, and the other group has " << sea.members(BAY) << ", so Elm goes below Ash\n";
    sea.join(ELM, BAY);
    show("", sea);
    std::cout << "  so nobody gets further from the top, except those in the smaller group\n";

    std::cout << "\nThe way gets shorter\n";
    const int bridges[][2] = {{ASH, BAY}, {COVE, DALE}, {ASH, COVE}, {ELM, FERN}, {GLEN, HILL}, {ELM, GLEN}, {ASH, ELM}};
    for (auto [a, b] : bridges) {
        other.join(a, b);
    }
    show("the same islands, but all bridges were built between groups of the same size: ", other);
    std::cout << "  from Hill to the top it is " << steps_up(other, HILL) << " steps, over Glen and Elm to Ash\n";
    other.find(HILL);
    show("and now all three point straight at the top: ", other);
    std::cout << "  the next time, it is " << steps_up(other, HILL) << " step\n";

    std::cout << "\nAny type of element\n";
    DisjointSet<Island> islands(2);
    islands.add({"Ash", 3});
    islands.add({"Bay", 7});
    islands.join(0, 1);
    std::cout << "  DisjointSet<Island>: the top of " << islands.element(1) << " is " << islands.element(islands.find(1)) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1024;
    static long costs[n];
    Sea many(n);
    for (int i = 0; i < n; i++) {
        many.add("island " + std::to_string(i));
    }
    for (int half = 1; half < n; half *= 2) {
        for (int i = 0; i < n; i += 2 * half) {
            many.join(i, i + half);
        }
    }
    std::cout << "  1,024 islands, always joined in groups of the same size, which is the worst that can happen\n";
    for (int round = 1; round <= 2; round++) {
        long deepest = 0;
        for (int i = 0; i < n; i++) {
            costs[i] = steps_up(many, n - 1 - i);
            many.find(n - 1 - i);
            deepest = costs[i] + 1 > deepest ? costs[i] + 1 : deepest;
        }
        print_costs(round == 1 ? "each island looks for its top" : "and once more", costs, n, "steps up");
        if (round == 1) {
            std::cout << "  call stack: one call for each step and one for the top, " << deepest << " deep at most, so it cannot overflow\n";
        }
    }
    std::cout << "  find, connected and join: average almost O(1) over many, worst O(log n) for a single one\n";
    std::cout << "  without the two rules, the islands could stand in one long line, and then it would be O(n)\n";
    std::cout << "  space: O(n), two numbers for each island\n";
    std::cout << "  what it cannot do: take a bridge away again\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
