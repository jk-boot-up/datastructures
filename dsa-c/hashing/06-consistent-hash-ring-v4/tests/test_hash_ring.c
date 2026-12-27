/** Every behaviour the ring must have, including its edge cases. */
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "hash_ring.h"

enum { KEYS = 2000 };
static char key[KEYS][12];

static void make(HashRing *ring, int points_per_node) {
    create(ring, points_per_node, hash_string, equal_strings, hash_string);
}

static void make_abc(HashRing *ring, int points_per_node) {
    make(ring, points_per_node);
    CHECK_INT(add_node(ring, "a"), STATUS_OK);
    CHECK_INT(add_node(ring, "b"), STATUS_OK);
    CHECK_INT(add_node(ring, "c"), STATUS_OK);
}

static const char *owner(const HashRing *ring, const char *k) {
    const void *node;
    return node_for(ring, k, &node) == STATUS_OK ? node : "";
}

static void an_empty_ring_has_no_owner(void) {
    HashRing ring;
    make(&ring, 3);
    CHECK_STR(owner(&ring, "a"), "");
    CHECK_INT(remove_node(&ring, "a"), STATUS_NOT_FOUND);
    destroy(&ring);
}

static void the_points_are_sorted(void) {
    HashRing ring;
    make_abc(&ring, 50);
    CHECK_INT(ring.size, 150);
    for (int i = 1; i < ring.size; i++) {
        CHECK(ring.points[i - 1].position <= ring.points[i].position);
    }
    destroy(&ring);
}

static void the_owner_is_the_first_point_at_or_after_the_key(void) {
    HashRing ring;
    make_abc(&ring, 10);
    for (int k = 0; k < KEYS; k++) {
        uint32_t position = position_of(hash_string(key[k]));
        const char *expected = ring.points[0].node;
        for (int i = ring.size - 1; i >= 0 && ring.points[i].position >= position; i--) {
            expected = ring.points[i].node;
        }
        CHECK_STR(owner(&ring, key[k]), expected);
    }
    destroy(&ring);
}

static void adding_a_node_only_moves_keys_to_it_and_removing_it_moves_them_back(void) {
    static const char *before[KEYS];
    HashRing ring;
    make_abc(&ring, 100);
    for (int k = 0; k < KEYS; k++) {
        before[k] = owner(&ring, key[k]);
    }
    add_node(&ring, "d");
    int moved = 0;
    for (int k = 0; k < KEYS; k++) {
        if (strcmp(owner(&ring, key[k]), before[k]) != 0) {
            CHECK_STR(owner(&ring, key[k]), "d");
            moved++;
        }
    }
    CHECK(moved > 300 && moved < 700);
    CHECK_INT(remove_node(&ring, "d"), STATUS_OK);
    CHECK_INT(remove_node(&ring, "d"), STATUS_NOT_FOUND);
    for (int k = 0; k < KEYS; k++) {
        CHECK_STR(owner(&ring, key[k]), before[k]);
    }
    destroy(&ring);
}

void run_tests(void) {
    for (int i = 0; i < KEYS; i++) {
        snprintf(key[i], sizeof key[i], "key %d", i);
    }
    RUN(an_empty_ring_has_no_owner);
    RUN(the_points_are_sorted);
    RUN(the_owner_is_the_first_point_at_or_after_the_key);
    RUN(adding_a_node_only_moves_keys_to_it_and_removing_it_moves_them_back);
}
