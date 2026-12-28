/** Every behaviour the quadtree must have, including its edge cases. */
#include <climits>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "quadtree.hpp"

static const int SIDE = 32;

static Tree tree(int x, int y) {
    return {std::to_string(x) + "/" + std::to_string(y), x, y};
}

/** Checks the numbers, the places and the splits. Returns the number of trees. */
static int check(const Square &square, int x, int y, int side) {
    int found = static_cast<int>(square.trees.size()), half = side / 2;
    for (const Tree &tree : square.trees) {
        CHECK(x <= tree.x && tree.x < x + side && y <= tree.y && tree.y < y + side);
    }
    for (int i = 0; square.is_split() && i < 4; i++) {
        found += check(square.quarters[static_cast<size_t>(i)], x + i % 2 * half, y + i / 2 * half, half);
    }
    CHECK_EQ(square.count, found);
    CHECK_EQ(square.is_split(), found > 4);
    return found;
}

static bool refuses_side(int side) {
    try {
        Quadtree map(side);
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

static bool refuses_place(Quadtree &map, int x, int y) {
    try {
        map.insert(tree(x, y));
    } catch (const std::out_of_range &) {
        return true;
    }
    return false;
}

static void a_new_map_is_one_empty_square() {
    Quadtree map(8);
    CHECK_EQ(map.size(), 0);
    CHECK(!map.root().is_split());
    CHECK(map.at(1, 1) == nullptr);
    CHECK(!map.remove(1, 1));
    CHECK_EQ(map.inside({0, 7, 0, 7}), "");
    CHECK_EQ(map.count({0, 7, 0, 7}), 0);
}

static void the_side_must_be_a_power_of_two() {
    for (int side : {0, -8, 3, 100, INT_MIN, INT_MAX}) {
        CHECK(refuses_side(side));
    }
    Quadtree smallest(1), largest(1 << 30);
    CHECK(smallest.insert(tree(0, 0)));
    CHECK(largest.insert(tree((1 << 30) - 1, 0)));
}

static void places_outside_the_map_are_refused() {
    Quadtree map(8);
    CHECK(refuses_place(map, 8, 0));
    CHECK(refuses_place(map, 0, 8));
    CHECK(refuses_place(map, -1, 0));
    CHECK(refuses_place(map, 0, -1));
    CHECK(map.at(8, 0) == nullptr);
    CHECK_EQ(map.size(), 0);
}

static void one_place_holds_one_tree() {
    Quadtree map(8);
    CHECK(map.insert(tree(3, 4)));
    CHECK(!map.insert({"other", 3, 4}));
    CHECK_EQ(map.at(3, 4)->name, "3/4");
    CHECK_EQ(map.size(), 1);
}

static void the_fifth_tree_splits_and_its_removal_gathers() {
    Quadtree map(1 << 30);
    for (int i = 0; i < 5; i++) {
        CHECK(!map.root().is_split());
        map.insert(tree(i, 0));
    }
    CHECK(map.root().is_split());
    CHECK_EQ(check(map.root(), 0, 0, 1 << 30), 5);
    CHECK(map.remove(2, 0));
    CHECK(!map.root().is_split());
    CHECK_EQ(check(map.root(), 0, 0, 1 << 30), 4);
}

static void a_full_map_holds_every_place() {
    Quadtree map(16);
    for (int i = 0; i < 256; i++) {
        CHECK(map.insert(tree(i / 16, i % 16)));
    }
    CHECK_EQ(check(map.root(), 0, 0, 16), 256);
    CHECK_EQ(map.count({-5, 100, -5, 100}), 256);
    for (int i = 0; i < 256; i++) {
        CHECK(map.remove(i / 16, i % 16));
    }
    CHECK_EQ(check(map.root(), 0, 0, 16), 0);
}

static void it_agrees_with_a_plain_map_on_random_work() {
    std::mt19937 random(127);
    auto below = [&random](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
    for (int round = 0; round < 60; round++) {
        bool in[SIDE][SIDE] = {};
        Quadtree map(SIDE);
        int width = 4 + below(29), size = 0;
        for (int step = 0; step < 200; step++) {
            int x = below(width), y = below(width);
            bool adding = below(10) < (step < 100 ? 8 : 3);
            CHECK_EQ(map.at(x, y) != nullptr, in[x][y]);
            CHECK_EQ(adding ? map.insert(tree(x, y)) : map.remove(x, y), in[x][y] != adding);
            size += adding - in[x][y];
            in[x][y] = adding;
            CHECK_EQ(map.size(), size);
            CHECK_EQ(check(map.root(), 0, 0, SIDE), size);

            Area area = {x - 3, x + below(12), y - 3, y + below(12)};
            std::multiset<std::string> expected, found;
            for (int i = 0; i < SIDE * SIDE; i++) {
                if (in[i / SIDE][i % SIDE] && area.has(tree(i / SIDE, i % SIDE))) {
                    expected.insert(tree(i / SIDE, i % SIDE).name);
                }
            }
            std::istringstream names(map.inside(area));
            for (std::string name; names >> name; ) {
                if (name.back() == ',') {
                    name.pop_back();
                }
                found.insert(name);
            }
            CHECK(found == expected);
            CHECK_EQ(map.count(area), static_cast<int>(expected.size()));
        }
    }
}

void run_tests() {
    RUN(a_new_map_is_one_empty_square);
    RUN(the_side_must_be_a_power_of_two);
    RUN(places_outside_the_map_are_refused);
    RUN(one_place_holds_one_tree);
    RUN(the_fifth_tree_splits_and_its_removal_gathers);
    RUN(a_full_map_holds_every_place);
    RUN(it_agrees_with_a_plain_map_on_random_work);
}
