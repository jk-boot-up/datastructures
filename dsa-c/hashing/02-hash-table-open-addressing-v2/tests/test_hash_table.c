/** Every behaviour the hash table must have, including its edge cases. */
#include <stdio.h>
#include <stdlib.h>

#include "check.h"
#include "hash_table.h"

static void make(HashTable *table) {
    create(table, hash_string, equal_strings);
}

/** The value for a key, or "" when it is not there. */
static const char *value_of(const HashTable *table, const char *key) {
    const void *value;
    return get(table, key, &value) == STATUS_OK ? value : "";
}

static void an_empty_table_has_nothing(void) {
    HashTable table;
    make(&table);
    CHECK_STR(value_of(&table, "a"), "");
    CHECK_INT(delete_key(&table, "a"), STATUS_NOT_FOUND);
    destroy(&table);
}

static void probing_goes_round_the_end(void) {
    static const char *HOME_7[] = {"OWL3", "SUN3", "RED0"};
    HashTable table;
    make(&table);
    for (int i = 0; i < 3; i++) {
        CHECK_INT(home_of(&table, HOME_7[i]), 7);
        CHECK_INT(put(&table, HOME_7[i], HOME_7[i]), STATUS_OK);
    }
    CHECK_STR(table.slots[7].key, "OWL3");
    CHECK_STR(table.slots[0].key, "SUN3");
    CHECK_STR(table.slots[1].key, "RED0");
    CHECK_STR(value_of(&table, "RED0"), "RED0");
    destroy(&table);
}

static void a_marker_keeps_later_keys_reachable_and_is_used_again(void) {
    HashTable table;
    make(&table);
    put(&table, "AaAa", "1");
    put(&table, "AaBB", "2");
    put(&table, "BBAa", "3");
    CHECK_INT(delete_key(&table, "AaBB"), STATUS_OK);
    CHECK_STR(value_of(&table, "BBAa"), "3");
    int marked = (home_of(&table, "AaAa") + 1) % 8;
    CHECK_INT(table.slots[marked].state, SLOT_LEFT);
    CHECK_INT(put(&table, "BBAa", "again"), STATUS_REPLACED);
    CHECK_INT(table.slots[marked].state, SLOT_LEFT);
    CHECK_INT(put(&table, "BBBB", "4"), STATUS_OK);
    CHECK_STR(table.slots[marked].key, "BBBB");
    destroy(&table);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { KEYS = 400 };
    static char key[KEYS][8];
    static const char *NAMES[] = {"red", "green", "blue"};
    const char *expected[KEYS] = {0};
    int size = 0;
    HashTable table;
    make(&table);
    srand(41);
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
        CHECK(4 * table.used <= 3 * table.capacity);
    }
    CHECK(table.capacity <= 1024);
    destroy(&table);
}

void run_tests(void) {
    RUN(an_empty_table_has_nothing);
    RUN(probing_goes_round_the_end);
    RUN(a_marker_keeps_later_keys_reachable_and_is_used_again);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}
