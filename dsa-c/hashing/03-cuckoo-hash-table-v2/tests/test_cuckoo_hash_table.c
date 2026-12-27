/** Every behaviour the cuckoo hash table must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>

#include "check.h"
#include "cuckoo_hash_table.h"

static void make(CuckooHashTable *table) {
    create(table, hash_string, equal_strings);
}

/** The value for a key, or "" when it is not there. */
static const char *value_of(const CuckooHashTable *table, const char *key) {
    const void *value;
    return get(table, key, &value) == STATUS_OK ? value : "";
}

static void an_empty_table_has_nothing(void) {
    CuckooHashTable table;
    make(&table);
    CHECK_STR(value_of(&table, "a"), "");
    CHECK_INT(delete_key(&table, "a"), STATUS_NOT_FOUND);
    destroy(&table);
}

static void an_entry_pushed_out_goes_to_its_other_slot(void) {
    CuckooHashTable table;
    make(&table);
    put(&table, "Ann", "1");
    put(&table, "Dan", "2");
    CHECK_STR(table.rows[0][slot_of(&table, 0, "Dan")].key, "Dan");
    CHECK_STR(table.rows[1][slot_of(&table, 1, "Ann")].key, "Ann");
    CHECK_STR(value_of(&table, "Ann"), "1");
    destroy(&table);
}

static void three_keys_with_the_same_two_slots_make_it_grow(void) {
    static const char *NAMES[] = {"Cat", "Leo", "Ida"};
    CuckooHashTable table;
    make(&table);
    for (int i = 0; i < 3; i++) {
        CHECK_INT(put(&table, NAMES[i], NAMES[i]), STATUS_OK);
    }
    CHECK_INT(table.capacity, 32);          /* at 16 the three still share both slots */
    for (int i = 0; i < 3; i++) {
        CHECK_STR(value_of(&table, NAMES[i]), NAMES[i]);
    }
    destroy(&table);
}

static void a_third_key_with_one_hash_is_refused_and_nothing_is_lost(void) {
    CuckooHashTable table;
    make(&table);
    put(&table, "AaAa", "1");
    put(&table, "AaBB", "2");
    CHECK_INT(put(&table, "BBBB", "3"), STATUS_SAME_HASH);
    CHECK_STR(value_of(&table, "AaAa"), "1");
    CHECK_STR(value_of(&table, "AaBB"), "2");
    CHECK_INT(table.size, 2);
    CHECK_INT(put(&table, "AaAa", "again"), STATUS_REPLACED);
    destroy(&table);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { KEYS = 400 };
    static char key[KEYS][8];
    static const char *NAMES[] = {"red", "green", "blue"};
    const char *expected[KEYS] = {0};
    int size = 0;
    CuckooHashTable table;
    make(&table);
    srand(43);
    for (int i = 0; i < KEYS; i++) {
        snprintf(key[i], sizeof key[i], "k%d", i);
    }
    for (int i = 0; i < 8000; i++) {
        int k = rand() % KEYS;
        if (rand() % 2 == 0) {
            const char *name = NAMES[rand() % 3];
            CHECK_INT(put(&table, key[k], name), expected[k] == NULL ? STATUS_OK : STATUS_REPLACED);
            size += expected[k] == NULL;
            expected[k] = name;
        } else {
            CHECK_INT(delete_key(&table, key[k]), expected[k] == NULL ? STATUS_NOT_FOUND : STATUS_OK);
            size -= expected[k] != NULL;
            expected[k] = NULL;
        }
        int probe = rand() % KEYS;
        CHECK_STR(value_of(&table, key[probe]), expected[probe] == NULL ? "" : expected[probe]);
        CHECK_INT(table.size, size);
    }
    destroy(&table);
}

void run_tests(void) {
    RUN(an_empty_table_has_nothing);
    RUN(an_entry_pushed_out_goes_to_its_other_slot);
    RUN(three_keys_with_the_same_two_slots_make_it_grow);
    RUN(a_third_key_with_one_hash_is_refused_and_nothing_is_lost);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}
