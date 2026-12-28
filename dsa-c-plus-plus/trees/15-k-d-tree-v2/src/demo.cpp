/** Follows somebody in a town who wants to know the nearest bus stop. */
#include <iostream>
#include <string>
#include <vector>

#include "costs.hpp"
#include "kd_tree.hpp"
#include "mixed.hpp"

using Node = KdTree::Node;

/** Writes a node as (left name right). */
static std::string shape(const Node *node) {
    if (node == nullptr) {
        return "-";
    }
    return node->left == nullptr && node->right == nullptr ? node->stop.name
         : "(" + shape(node->left) + " " + node->stop.name + " " + shape(node->right) + ")";
}

static long distance(const Stop &stop, int x, int y) {
    long dx = x - stop.x, dy = y - stop.y;
    return dx * dx + dy * dy;
}

/** Counts the stops that a search for the nearest one looks at. best is the smallest distance so far. */
static int looked_at(const Node *node, int x, int y, long &best) {
    if (node == nullptr) {
        return 0;
    }
    long here = distance(node->stop, x, y);
    best = here < best ? here : best;
    long gap = node->by_x ? x - node->stop.x : y - node->stop.y;
    int n = 1 + looked_at(gap < 0 ? node->left : node->right, x, y, best);
    return gap * gap < best ? n + looked_at(gap < 0 ? node->right : node->left, x, y, best) : n;
}

static int looks(const KdTree &stops, int x, int y) {
    long best = 1L << 40;
    return looked_at(stops.root(), x, y, best);
}

int main() {
    std::cout << "Which bus stop is nearest?\n";
    std::vector<Stop> town = {{"Harbour", 2, 3}, {"School", 4, 7}, {"Library", 5, 4}, {"Station", 7, 2}, {"Market", 8, 1}, {"Park", 9, 6}};
    std::cout << "  a town has six stops, each with an x and a y on the map: ";
    for (size_t i = 0; i < town.size(); i++) {
        std::cout << (i > 0 ? ", " : "") << town[i].name << ' ' << town[i].x << ',' << town[i].y;
    }
    std::cout << "\n  a list would have to measure the way to every stop, and a big city has thousands\n";
    std::cout << "  sorting them by x alone is no help: a stop with nearly the same x can be far away in y\n";

    std::cout << "\nCut the map in two, again and again\n";
    KdTree stops;
    stops.insert_balanced(town);
    std::cout << "  Station has the middle x, so a line through it cuts the map into left and right\n";
    std::cout << "  the left part is cut by y through Library, the right part by y through Park\n";
    std::cout << "  as (left stop right): " << shape(stops.root()) << '\n';

    std::cout << "\nStanding at 9,2\n";
    std::cout << "  nearest: " << stops.nearest(9, 2)->name << ", after looking at " << looks(stops, 9, 2) << " stops of " << stops.size() << '\n';
    std::cout << "  Station's line is 2 away and Market is nearer, so nothing to the left of the line can win\n";

    std::cout << "\nStanding at 2,5\n";
    std::cout << "  nearest: " << stops.nearest(2, 5)->name << ", after looking at " << looks(stops, 2, 5) << '\n';
    std::cout << "  on this side of Library's line the best is School, but the line is only 1 away\n";
    std::cout << "  so the other side is looked at too, and Harbour is there\n";

    std::cout << "\nStops on a part of the map\n";
    std::cout << "  x from 4 to 8 and y from 1 to 4: " << stops.inside(4, 8, 1, 4) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    std::vector<Stop> city;
    KdTree low, line, circle;
    for (int i = 0; i < n; i++) {
        city.push_back({"stop", order[i], i});
        line.insert({"stop", i, i});
    }
    low.insert_balanced(city);
    static long low_costs[n], line_costs[n];
    for (int i = 0; i < n; i++) {
        low_costs[i] = looks(low, i * 617 % n, i * 389 % n);
        line_costs[i] = looks(line, i, i);
    }
    print_costs(("1,000 stops all over a city, the middle one first, in " + std::to_string(low.rows()) + " rows").c_str(), low_costs, n, "stops looked at");
    print_costs(("1,000 stops on one straight road, added from end to end, in " + std::to_string(line.rows()) + " rows").c_str(), line_costs, n, "stops looked at");
    const int radius = 65;
    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            if (x * x + y * y == radius * radius) {
                circle.insert({"stop", x, y});
            }
        }
    }
    std::cout << "  " << circle.size() << " stops in a circle, and you in the middle: " << looks(circle, 0, 0) << " looked at, since all are equally far\n";
    std::cout << "  nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)\n";
    std::cout << "  insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)\n";
    std::cout << "  call stack: one call for each row, " << low.rows() << " deep in the city and " << line.rows() << " on the road\n";
    std::cout << "  space: O(n), one node for each stop\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
