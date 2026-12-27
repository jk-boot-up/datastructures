/** Every behaviour the skip list must have, including its edge cases. */
#include <stdlib.h>

#include "check.h"
#include "skip_list.h"

enum { KEYS = 300 };
static int key[KEYS];

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static void make(SkipList *list, Coin coin) {
    create(list, coin, compare_int);
}

static Status put(SkipList *list, int k, const char *value, int levels) {
    return insert(list, &key[k], value, levels);
}

/** The value for a key, or "" when it is not there. */
static const char *value_of(const SkipList *list, int k) {
    const void *value;
    return find(list, &key[k], &value) == STATUS_OK ? value : "";
}

static void an_empty_list_finds_nothing(void) {
    SkipList list;
    make(&list, 1);
    CHECK_STR(value_of(&list, 5), "");
    CHECK_INT(delete_key(&list, &key[5]), STATUS_NOT_FOUND);
    CHECK_INT(list.level, 1);
    destroy(&list);
}

static void keys_are_kept_in_order_on_every_level(void) {
    SkipList list;
    make(&list, 1);
    put(&list, 30, "c", 2);
    put(&list, 10, "a", 3);
    put(&list, 20, "b", 1);
    const struct node *a = list.head->forward[2];
    CHECK_STR(a->value, "a");
    CHECK(a->forward[2] == NULL);
    CHECK_STR(a->forward[1]->value, "c");
    CHECK_STR(a->forward[0]->value, "b");
    CHECK_STR(a->forward[0]->forward[0]->value, "c");
    CHECK_INT(list.level, 3);
    destroy(&list);
}

static void a_refused_duplicate_changes_nothing(void) {
    SkipList list;
    make(&list, 1);
    CHECK_INT(put(&list, 1, "a", 1), STATUS_OK);
    CHECK_INT(put(&list, 1, "x", 5), STATUS_DUPLICATE);
    CHECK_INT(list.level, 1);
    CHECK_INT(list.size, 1);
    CHECK_STR(value_of(&list, 1), "a");
    destroy(&list);
}

static void deleting_unlinks_every_level_and_lowers_the_list(void) {
    SkipList list;
    make(&list, 1);
    put(&list, 1, "a", 1);
    put(&list, 2, "b", 4);
    put(&list, 3, "c", 2);
    CHECK_INT(delete_key(&list, &key[2]), STATUS_OK);
    CHECK_INT(list.level, 2);
    CHECK_STR(list.head->forward[1]->value, "c");
    CHECK_STR(value_of(&list, 2), "");
    CHECK_INT(delete_key(&list, &key[2]), STATUS_NOT_FOUND);
    destroy(&list);
}

static void it_agrees_with_a_plain_table_on_random_work(void) {
    static const char *NAMES[] = {"red", "green", "blue"};
    const char *expected[KEYS] = {0};
    int size = 0;
    SkipList list;
    make(&list, 5);
    srand(31);
    for (int i = 0; i < 8000; i++) {
        int k = rand() % KEYS;
        if (rand() % 2 == 0) {
            const char *name = NAMES[rand() % 3];
            Status status = put(&list, k, name, toss_for_levels(&list));
            CHECK_INT(status, expected[k] == NULL ? STATUS_OK : STATUS_DUPLICATE);
            if (expected[k] == NULL) {
                expected[k] = name;
                size++;
            }
        } else {
            CHECK_INT(delete_key(&list, &key[k]), expected[k] == NULL ? STATUS_NOT_FOUND : STATUS_OK);
            size -= expected[k] != NULL;
            expected[k] = NULL;
        }
        int probe = rand() % KEYS;
        CHECK_STR(value_of(&list, probe), expected[probe] == NULL ? "" : expected[probe]);
        CHECK_INT(list.size, size);
    }
    destroy(&list);
}

static void an_unlucky_coin_always_gives_one_level(void) {
    SkipList list;
    make(&list, 0);
    for (int i = 0; i < 20; i++) {
        CHECK_INT(toss_for_levels(&list), 1);
    }
    destroy(&list);
}

void run_tests(void) {
    for (int i = 0; i < KEYS; i++) {
        key[i] = i;
    }
    RUN(an_empty_list_finds_nothing);
    RUN(keys_are_kept_in_order_on_every_level);
    RUN(a_refused_duplicate_changes_nothing);
    RUN(deleting_unlinks_every_level_and_lowers_the_list);
    RUN(it_agrees_with_a_plain_table_on_random_work);
    RUN(an_unlucky_coin_always_gives_one_level);
}
