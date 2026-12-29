/** Every behaviour the groups must have, including their edge cases. */
#include <stdlib.h>

#include "check.h"
#include "disjoint_set.h"

static void make(DisjointSet *set, int n) {
    CHECK_INT(create(set, n), STATUS_OK);
    for (int i = 0; i < n; i++) {
        CHECK_INT(add(set, "e"), STATUS_OK);
    }
}

static void every_element_starts_alone(void) {
    DisjointSet set;
    make(&set, 3);
    CHECK_INT(set.groups, 3);
    CHECK_INT(find_top(&set, 2), 2);
    CHECK(connected(&set, 1, 1));
    CHECK(!connected(&set, 0, 1));
    destroy(&set);
}

static void joining_twice_changes_nothing(void) {
    DisjointSet set;
    make(&set, 4);
    CHECK_INT(join(&set, 0, 1), STATUS_OK);
    CHECK_INT(join(&set, 1, 0), STATUS_ALREADY_JOINED);
    CHECK_INT(join(&set, 2, 2), STATUS_ALREADY_JOINED);
    CHECK_INT(join(&set, 2, 1), STATUS_OK);
    CHECK_INT(set.groups, 2);
    CHECK_INT(members_of(&set, 2), 3);
    CHECK_INT(members_of(&set, 3), 1);
    destroy(&set);
}

static void the_larger_group_keeps_its_top(void) {
    DisjointSet set;
    make(&set, 4);
    join(&set, 1, 2);
    join(&set, 3, 2);
    CHECK_INT(find_top(&set, 3), 1);
    join(&set, 0, 3);
    CHECK_INT(find_top(&set, 0), 1);
    destroy(&set);
}

static void a_search_makes_the_way_short(void) {
    DisjointSet set;
    make(&set, 8);
    for (int half = 1; half < 8; half *= 2) {
        for (int i = 0; i < 8; i += 2 * half) {
            join(&set, i, i + half);
        }
    }
    CHECK_INT(set.above[7], 6);
    CHECK_INT(find_top(&set, 7), 0);
    CHECK_INT(set.above[7], 0);
    CHECK_INT(set.above[6], 0);
    CHECK_INT(set.above[5], 4);
    destroy(&set);
}

static void wrong_numbers_and_too_many_elements_are_refused(void) {
    DisjointSet set;
    make(&set, 2);
    CHECK_INT(add(&set, "x"), STATUS_OVERFLOW);
    CHECK_INT(find_top(&set, 2), NO_SUCH_ELEMENT);
    CHECK_INT(join(&set, 0, -1), STATUS_NOT_FOUND);
    CHECK(!connected(&set, 5, 5));
    CHECK_INT(members_of(&set, 5), 0);
    destroy(&set);
}

static void it_agrees_with_plain_group_numbers_on_random_work(void) {
    srand(83);
    for (int round = 0; round < 50; round++) {
        DisjointSet set;
        int group[100], n = 1 + rand() % 100, groups = n;
        make(&set, n);
        for (int i = 0; i < n; i++) {
            group[i] = i;
        }
        for (int i = 0; i < 2 * n; i++) {
            int a = rand() % n, b = rand() % n, one = group[a], other = group[b], members = 0;
            CHECK_INT(connected(&set, a, b), one == other);
            if (rand() % 3 == 0) {
                CHECK_INT(join(&set, a, b), one == other ? STATUS_ALREADY_JOINED : STATUS_OK);
                groups -= one != other;
                for (int k = 0; k < n; k++) {
                    group[k] = group[k] == other ? one : group[k];
                }
            }
            for (int k = 0; k < n; k++) {
                members += group[k] == group[a];
            }
            CHECK_INT(members_of(&set, a), members);
            CHECK_INT(set.groups, groups);
        }
        destroy(&set);
    }
}

void run_tests(void) {
    RUN(every_element_starts_alone);
    RUN(joining_twice_changes_nothing);
    RUN(the_larger_group_keeps_its_top);
    RUN(a_search_makes_the_way_short);
    RUN(wrong_numbers_and_too_many_elements_are_refused);
    RUN(it_agrees_with_plain_group_numbers_on_random_work);
}
