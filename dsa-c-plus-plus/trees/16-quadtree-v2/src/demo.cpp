/** Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. */
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "costs.hpp"
#include "mixed.hpp"
#include "quadtree.hpp"

/** Writes a square with its trees as [name name], an empty one as -, and a split one as (four quarters). */
static std::string shape(const Square &square) {
    if (square.count == 0) {
        return "-";
    }
    std::string out;
    for (const Tree &tree : square.trees) {
        out += (out.empty() ? "" : " ") + tree.name;
    }
    for (const Square &quarter : square.quarters) {
        out += (out.empty() ? "" : " ") + shape(quarter);
    }
    return square.is_split() ? "(" + out + ")" : "[" + out + "]";
}

/** The number of squares, the split ones included. */
static int squares(const Square &square) {
    int n = 1;
    for (const Square &quarter : square.quarters) {
        n += squares(quarter);
    }
    return n;
}

static int rows(const Square &square) {
    int most = 0;
    for (const Square &quarter : square.quarters) {
        most = std::max(most, rows(quarter));
    }
    return most + 1;
}

/** Counts the squares that are opened to find the trees in an area, or only their number. */
static int opened(const Square &square, const Area &area, bool only_number) {
    if (area.misses(square) || (only_number && area.covers(square))) {
        return 0;
    }
    int n = 1;
    for (const Square &quarter : square.quarters) {
        n += opened(quarter, area, only_number);
    }
    return n;
}

int main() {
    std::cout << "Which trees are on the screen?\n";
    std::vector<Tree> trees = {{"Oak", 2, 3}, {"Ash", 12, 4}, {"Elm", 5, 13}, {"Fir", 10, 11}, {"Yew", 3, 1},
                               {"Lime", 1, 2}, {"Pine", 6, 2}, {"Birch", 2, 1}, {"Maple", 13, 14}, {"Beech", 5, 6}};
    std::cout << "  the map of a park is 16 wide and 16 high, and has ten trees: ";
    for (size_t i = 0; i < trees.size(); i++) {
        std::cout << (i > 0 ? ", " : "") << trees[i].name << ' ' << trees[i].x << ',' << trees[i].y;
    }
    std::cout << "\n  the screen of a phone shows a part of the map, and has to find the trees on that part\n";
    std::cout << "  a list would have to look at every tree each time the map moves, and a big park has thousands\n";

    std::cout << "\nOne square, until it is full\n";
    Quadtree park(16);
    for (size_t i = 0; i < 4; i++) {
        park.insert(trees[i]);
    }
    std::cout << "  a square has room for four trees, so at first the whole park is one square: " << shape(park.root()) << '\n';
    park.insert(trees[4]);
    std::cout << "  Yew is the fifth, so the square is split into four quarters, and each tree moves to its own\n";
    std::cout << "  as (south-west south-east north-west north-east): " << shape(park.root()) << '\n';

    std::cout << "\nSmall squares only where it is crowded\n";
    for (size_t i = 5; i < trees.size(); i++) {
        park.insert(trees[i]);
    }
    std::cout << "  with all ten trees: " << shape(park.root()) << '\n';
    std::cout << "  only the south-west was too full, so only the south-west was split again\n";

    std::cout << "\nZooming in\n";
    std::cout << "  zoomed out, there is one number for each quarter: ";
    for (size_t i = 0; i < 4; i++) {
        std::cout << (i > 0 ? ", " : "") << park.root().quarters[i].count;
    }
    std::cout << "\n  each square knows how many trees it has, so no tree had to be looked at\n";
    Area screen = {4, 11, 0, 7};
    std::cout << "  zoomed in on x from 4 to 11 and y from 0 to 7: " << park.inside(screen) << ", after opening "
              << opened(park.root(), screen, false) << " squares of " << squares(park.root()) << '\n';
    std::cout << "  the crowded corner is not on the screen, so its four trees were never looked at\n";

    std::cout << "\nTwo trees are cut down\n";
    park.remove(6, 2);
    park.remove(1, 2);
    std::cout << "  without Pine and Lime the south-west has four trees left, and they fit in one square again\n";
    std::cout << "  now: " << shape(park.root()) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    Quadtree wood(1024);
    for (int i = 0; i < n; i++) {
        wood.insert({"tree", order[i], i});
    }
    static long at_costs[n], inside_costs[n], count_costs[n];
    for (int i = 0; i < n; i++) {
        at_costs[i] = opened(wood.root(), {order[i], order[i], i, i}, false);
        int x = i * 617 % 925, y = i * 389 % 925;
        inside_costs[i] = opened(wood.root(), {x, x + 99, y, y + 99}, false);
        count_costs[i] = opened(wood.root(), {x, x + 99, y, y + 99}, true);
    }
    std::cout << "  1,000 trees all over a map of 1,024 by 1,024 make " << squares(wood.root()) << " squares in " << rows(wood.root()) << " rows\n";
    print_costs("finding one of them by its place", at_costs, n, "squares opened");
    print_costs("all trees on a screen of 100 by 100", inside_costs, n, "squares opened");
    print_costs("only the number of trees on it", count_costs, n, "squares opened");
    Quadtree huge(1 << 20);
    for (int i = 0; i < 5; i++) {
        huge.insert({"tree", i, 0});
    }
    std::cout << "  five trees side by side on a map of 1,048,576 by 1,048,576: " << opened(huge.root(), {0, 0, 0, 0}, false)
              << " squares opened to find one of them\n";
    std::cout << "  they stay together in the same quarter, so the squares are halved again and again\n";
    std::cout << "  find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s\n";
    std::cout << "  trees on a screen: best O(1), average the few squares that the screen touches, worst all squares\n";
    std::cout << "  call stack: one call for each row, " << rows(huge.root()) << " deep here, and never more than 30\n";
    std::cout << "  space: average O(n), worst O(n log s), when crowded places need many rows of squares\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
