/** Every behaviour the ring must have, including its edge cases. */
#include <initializer_list>

#include "check.hpp"
#include "hash_ring.hpp"

using Ring = HashRing<std::string, std::string>;

static const int KEYS = 2000;

static std::string key(int i) {
    return "key " + std::to_string(i);
}

static void fill(Ring &ring, std::initializer_list<const char *> nodes) {
    for (const char *node : nodes) {
        ring.add(node);
    }
}

static void an_empty_ring_has_no_owner() {
    Ring ring(3);
    CHECK_THROWS(ring.node_for("a"), std::logic_error);
    CHECK(!ring.remove("a"));
}

static void the_points_are_sorted() {
    Ring ring(50);
    fill(ring, {"a", "b", "c"});
    CHECK_EQ(ring.size(), 150);
    for (int i = 1; i < ring.size(); i++) {
        CHECK(ring.point(i - 1).position <= ring.point(i).position);
    }
}

static void the_owner_is_the_first_point_at_or_after_the_key() {
    Ring ring(10);
    fill(ring, {"a", "b", "c"});
    for (int k = 0; k < KEYS; k++) {
        unsigned position = position_of(hash_of(key(k)));
        std::string expected = ring.point(0).node;
        for (int i = ring.size() - 1; i >= 0 && ring.point(i).position >= position; i--) {
            expected = ring.point(i).node;
        }
        CHECK_EQ(ring.node_for(key(k)), expected);
    }
}

static void adding_a_node_only_moves_keys_to_it_and_removing_it_moves_them_back() {
    static std::string before[KEYS];
    Ring ring(100);
    fill(ring, {"a", "b", "c"});
    for (int k = 0; k < KEYS; k++) {
        before[k] = ring.node_for(key(k));
    }
    ring.add("d");
    int moved = 0;
    for (int k = 0; k < KEYS; k++) {
        if (ring.node_for(key(k)) != before[k]) {
            CHECK_EQ(ring.node_for(key(k)), "d");
            moved++;
        }
    }
    CHECK(moved > 300 && moved < 700);
    CHECK(ring.remove("d"));
    CHECK(!ring.remove("d"));
    for (int k = 0; k < KEYS; k++) {
        CHECK_EQ(ring.node_for(key(k)), before[k]);
    }
}

void run_tests() {
    RUN(an_empty_ring_has_no_owner);
    RUN(the_points_are_sorted);
    RUN(the_owner_is_the_first_point_at_or_after_the_key);
    RUN(adding_a_node_only_moves_keys_to_it_and_removing_it_moves_them_back);
}
