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
    CHECK_INT(table.size, 0);
    CHECK_INT(table.capacity, 8);
    destroy(&table);
}

static void putting_the_same_key_again_replaces_the_value(void) {
    HashTable table;
    make(&table);
    CHECK_INT(put(&table, "a", "1"), STATUS_OK);
    char other[] = "a";                     /* an equal key at another address */
    CHECK_INT(put(&table, other, "2"), STATUS_REPLACED);
    CHECK_STR(value_of(&table, "a"), "2");
    CHECK_INT(table.size, 1);
    destroy(&table);
}

static void any_node_of_a_chain_can_be_deleted(void) {
    static const char *SAME_HASH[] = {"AaAa", "AaBB", "BBAa", "BBBB"};
    for (int gone = 0; gone < 4; gone++) {
        HashTable table;
        make(&table);
        for (int i = 0; i < 4; i++) {
            put(&table, SAME_HASH[i], SAME_HASH[i]);
        }
        CHECK_INT(bucket_of(&table, SAME_HASH[0]), bucket_of(&table, SAME_HASH[gone]));
        CHECK_INT(delete_key(&table, SAME_HASH[gone]), STATUS_OK);
        for (int i = 0; i < 4; i++) {
            CHECK_STR(value_of(&table, SAME_HASH[i]), i == gone ? "" : SAME_HASH[i]);
        }
        destroy(&table);
    }
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    enum { KEYS = 400 };
    static char key[KEYS][8];
    static const char *NAMES[] = {"red", "green", "blue"};
    const char *expected[KEYS] = {0};
    int size = 0;
    HashTable table;
    make(&table);
    srand(37);
    for (int i = 0; i < KEYS; i++) {
        snprintf(key[i], sizeof key[i], "k%d", i);
    }
    for (int i = 0; i < 8000; i++) {
        int k = rand() % KEYS;
        if (rand() % 3 > 0) {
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
        CHECK(4 * table.size <= 3 * table.capacity);
    }
    destroy(&table);
}

void run_tests(void) {
    RUN(an_empty_table_has_nothing);
    RUN(putting_the_same_key_again_replaces_the_value);
    RUN(any_node_of_a_chain_can_be_deleted);
    RUN(it_agrees_with_a_plain_table_on_random_work);
}
