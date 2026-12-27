/** Every behaviour the hash set must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "hash_set.h"

static void make(HashSet *set) {
    create(set, hash_string, equal_strings);
}

/** Adds one element for each letter of a string such as "abc". */
static void fill(HashSet *set, const char *letters) {
    static const char *LETTER[] = {"a", "b", "c", "d", "e"};
    make(set);
    for (; *letters != '\0'; letters++) {
        CHECK_INT(add(set, LETTER[*letters - 'a']), STATUS_OK);
    }
}

static int holds_exactly(const HashSet *set, const char *letters) {
    for (const char *c = letters; *c != '\0'; c++) {
        char element[2] = {*c, '\0'};
        if (!contains(set, element)) {
            return 0;
        }
    }
    return set->size == (int) strlen(letters);
}

static void an_empty_set_holds_nothing(void) {
    HashSet set;
    make(&set);
    CHECK(!contains(&set, "a"));
    CHECK_INT(take_out(&set, "a"), STATUS_NOT_FOUND);
    destroy(&set);
}

static void an_element_is_never_in_twice(void) {
    HashSet set;
    fill(&set, "ab");
    char other[] = "a";                     /* an equal element at another address */
    CHECK_INT(add(&set, other), STATUS_ALREADY_IN);
    CHECK(holds_exactly(&set, "ab"));
    CHECK_INT(take_out(&set, "a"), STATUS_OK);
    CHECK(holds_exactly(&set, "b"));
    CHECK_INT(add(&set, "a"), STATUS_OK);
    destroy(&set);
}

static void any_element_of_a_chain_can_be_taken_out(void) {
    static const char *SAME_HASH[] = {"AaAa", "AaBB", "BBAa", "BBBB"};
    for (int gone = 0; gone < 4; gone++) {
        HashSet set;
        make(&set);
        for (int i = 0; i < 4; i++) {
            add(&set, SAME_HASH[i]);
        }
        CHECK_INT(take_out(&set, SAME_HASH[gone]), STATUS_OK);
        for (int i = 0; i < 4; i++) {
            CHECK_INT(contains(&set, SAME_HASH[i]), i != gone);
        }
        destroy(&set);
    }
}

static void union_and_intersection_leave_both_sets_alone(void) {
    HashSet a, b, either, both;
    fill(&a, "abc");
    fill(&b, "bcde");
    make(&either);
    make(&both);
    CHECK_INT(add_all(&either, &a), STATUS_OK);
    CHECK_INT(add_all(&either, &b), STATUS_OK);
    CHECK_INT(add_common(&both, &a, &b), STATUS_OK);
    CHECK(holds_exactly(&either, "abcde"));
    CHECK(holds_exactly(&both, "bc"));
    CHECK(holds_exactly(&a, "abc"));
    CHECK(holds_exactly(&b, "bcde"));
    destroy(&a);
    destroy(&b);
    destroy(&either);
    destroy(&both);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { NAMES = 400 };
    static char name[NAMES][8];
    int in[NAMES] = {0}, size = 0;
    HashSet set;
    make(&set);
    srand(47);
    for (int i = 0; i < NAMES; i++) {
        snprintf(name[i], sizeof name[i], "k%d", i);
    }
    for (int i = 0; i < 8000; i++) {
        int k = rand() % NAMES;
        CHECK_INT(contains(&set, name[k]), in[k]);
        if (rand() % 2 == 0) {
            CHECK_INT(add(&set, name[k]), in[k] ? STATUS_ALREADY_IN : STATUS_OK);
            size += !in[k];
            in[k] = 1;
        } else {
            CHECK_INT(take_out(&set, name[k]), in[k] ? STATUS_OK : STATUS_NOT_FOUND);
            size -= in[k];
            in[k] = 0;
        }
        CHECK_INT(set.size, size);
    }
    destroy(&set);
}

void run_tests(void) {
    RUN(an_empty_set_holds_nothing);
    RUN(an_element_is_never_in_twice);
    RUN(any_element_of_a_chain_can_be_taken_out);
    RUN(union_and_intersection_leave_both_sets_alone);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}
