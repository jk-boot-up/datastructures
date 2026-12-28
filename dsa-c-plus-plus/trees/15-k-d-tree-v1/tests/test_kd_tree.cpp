/** Every behaviour the k-d tree must have, including its edge cases. */
#include <algorithm>
#include <climits>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "check.hpp"
#include "kd_tree.hpp"

static const int SIDE = 20;

static Stop at(int x, int y) {
    return {std::to_string(x) + "/" + std::to_string(y), x, y};
}

/** Checks that every stop is on the right side of all lines above it. Returns the number of nodes. */
static int check(const KdTree::Node *node, bool by_x, int from_x, int to_x, int from_y, int to_y) {
    if (node == nullptr) {
        return 0;
    }
    int x = node->stop.x, y = node->stop.y;
    CHECK_EQ(node->by_x, by_x);
    CHECK(from_x <= x && x <= to_x && from_y <= y && y <= to_y);
    return 1 + check(node->left, !by_x, from_x, by_x ? x : to_x, from_y, by_x ? to_y : y)
             + check(node->right, !by_x, by_x ? x : from_x, to_x, by_x ? from_y : y, to_y);
}

static void a_town_without_stops_has_no_nearest() {
    KdTree tree;
    CHECK(tree.nearest(1, 1) == nullptr);
    CHECK_EQ(tree.inside(0, 9, 0, 9), "");
    tree.insert_balanced({});
    CHECK_EQ(tree.size(), 0);
    CHECK_EQ(tree.rows(), 0);
}

static void one_place_holds_one_stop() {
    KdTree tree;
    CHECK(tree.insert(at(3, 4)));
    CHECK(!tree.insert({"other", 3, 4}));
    CHECK(tree.insert(at(3, 5)));
    CHECK(tree.insert(at(4, 4)));
    CHECK_EQ(tree.size(), 3);
    CHECK_EQ(tree.nearest(3, 4)->name, "3/4");
}

static void many_at_once_give_as_few_rows_as_possible() {
    std::vector<Stop> stops;
    for (int i = 0; i < 127; i++) {
        stops.push_back(at(i, i));
    }
    KdTree tree;
    tree.insert_balanced(stops);
    CHECK_EQ(tree.size(), 127);
    CHECK_EQ(tree.rows(), 7);
}

static void far_away_places_do_not_overflow() {
    KdTree tree;
    tree.insert(at(INT_MIN / 2, 0));
    tree.insert(at(INT_MAX / 2, 0));
    CHECK_EQ(tree.nearest(INT_MAX / 2, 5)->x, INT_MAX / 2);
}

static void it_agrees_with_a_plain_list_on_random_work() {
    std::mt19937 random(113);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    for (int round = 0; round < 200; round++) {
        bool in[SIDE][SIDE] = {};
        KdTree tree;
        int size = 0;
        std::vector<Stop> some;
        for (int i = below(60); i > 0; i--) {
            Stop stop = at(below(SIDE), below(SIDE));
            some.push_back(stop);
            size += !in[stop.x][stop.y];
            in[stop.x][stop.y] = true;
        }
        tree.insert_balanced(some);
        for (int i = 0; i < 20; i++) {
            Stop stop = at(below(SIDE), below(SIDE));
            CHECK_EQ(tree.insert(stop), !in[stop.x][stop.y]);
            size += !in[stop.x][stop.y];
            in[stop.x][stop.y] = true;
        }
        CHECK_EQ(tree.size(), size);
        CHECK_EQ(check(tree.root(), true, 0, SIDE, 0, SIDE), size);
        for (int i = 0; i < 20; i++) {
            int px = below(24) - 2, py = below(24) - 2;
            int to_x = px + below(8), to_y = py + below(8), best = INT_MAX;
            std::multiset<std::string> expected, found;
            for (int x = 0; x < SIDE; x++) {
                for (int y = 0; y < SIDE; y++) {
                    if (in[x][y]) {
                        best = std::min(best, (x - px) * (x - px) + (y - py) * (y - py));
                        if (px <= x && x <= to_x && py <= y && y <= to_y) {
                            expected.insert(at(x, y).name);
                        }
                    }
                }
            }
            const Stop *stop = tree.nearest(px, py);
            CHECK_EQ((stop->x - px) * (stop->x - px) + (stop->y - py) * (stop->y - py), best);
            std::istringstream names(tree.inside(px, to_x, py, to_y));
            for (std::string name; names >> name; ) {
                if (name.back() == ',') {
                    name.pop_back();
                }
                found.insert(name);
            }
            CHECK(found == expected);
        }
    }
}

void run_tests() {
    RUN(a_town_without_stops_has_no_nearest);
    RUN(one_place_holds_one_stop);
    RUN(many_at_once_give_as_few_rows_as_possible);
    RUN(far_away_places_do_not_overflow);
    RUN(it_agrees_with_a_plain_list_on_random_work);
}
