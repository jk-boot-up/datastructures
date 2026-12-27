/** Every behaviour the cache must have, including its edge cases. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "lru_cache.h"

static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"};

static void make(LruCache *cache, int capacity) {
    CHECK_INT(create(cache, capacity, hash_string, equal_strings), STATUS_OK);
}

/** The keys from newest to oldest, and a check that the line is the same read backwards. */
static const char *order(const LruCache *cache) {
    static char text[16];
    const struct entry *previous = NULL;
    text[0] = '\0';
    for (const struct entry *entry = cache->newest; entry != NULL; entry = entry->older) {
        CHECK(entry->newer == previous);
        strcat(text, entry->key);
        previous = entry;
    }
    CHECK(cache->oldest == previous);
    return text;
}

static const char *value_of(LruCache *cache, const char *key) {
    const void *value;
    return get(cache, key, &value) == STATUS_OK ? value : "";
}

static void a_miss_gives_nothing(void) {
    LruCache cache;
    make(&cache, 2);
    CHECK_STR(value_of(&cache, "a"), "");
    CHECK_STR(order(&cache), "");
    destroy(&cache);
    CHECK_INT(create(&cache, 0, hash_string, equal_strings), STATUS_BAD_CAPACITY);
}

static void the_least_recently_used_entry_is_dropped(void) {
    LruCache cache;
    make(&cache, 2);
    put(&cache, "a", "1");
    put(&cache, "b", "2");
    CHECK_STR(value_of(&cache, "a"), "1");
    put(&cache, "c", "3");
    CHECK_STR(value_of(&cache, "b"), "");
    CHECK_STR(order(&cache), "ca");
    CHECK_INT(cache.size, 2);
    destroy(&cache);
}

static void replacing_a_value_uses_the_entry_and_drops_nothing(void) {
    LruCache cache;
    make(&cache, 2);
    put(&cache, "a", "1");
    put(&cache, "b", "2");
    put(&cache, "a", "again");
    CHECK_STR(order(&cache), "ab");
    put(&cache, "c", "3");
    CHECK_STR(value_of(&cache, "a"), "again");
    destroy(&cache);
}

static void a_cache_for_one_works(void) {
    LruCache cache;
    make(&cache, 1);
    put(&cache, "a", "1");
    put(&cache, "b", "2");
    CHECK_STR(value_of(&cache, "b"), "2");
    CHECK_STR(order(&cache), "b");
    destroy(&cache);
}

/** The expected order is kept in a string of letters, newest first. */
static void it_agrees_with_a_plain_array_on_random_work(void) {
    char expected[16] = "";
    LruCache cache;
    make(&cache, 5);
    srand(53);
    for (int i = 0; i < 8000; i++) {
        const char *key = LETTERS[rand() % 10];
        char *there = strchr(expected, key[0]);
        int putting = rand() % 2 == 0;
        if (putting) {
            CHECK_INT(put(&cache, key, key), STATUS_OK);
        } else {
            CHECK_STR(value_of(&cache, key), there != NULL ? key : "");
        }
        if (putting || there != NULL) {
            size_t before = there != NULL ? (size_t) (there - expected) : strlen(expected);
            if (there == NULL) {
                expected[before < 5 ? before + 1 : 5] = '\0';       /* a new key: one more, or the last goes */
                before = before < 5 ? before : 4;
            }
            memmove(expected + 1, expected, before);
            expected[0] = key[0];
        }
        CHECK_STR(order(&cache), expected);
    }
    destroy(&cache);
}

void run_tests(void) {
    RUN(a_miss_gives_nothing);
    RUN(the_least_recently_used_entry_is_dropped);
    RUN(replacing_a_value_uses_the_entry_and_drops_nothing);
    RUN(a_cache_for_one_works);
    RUN(it_agrees_with_a_plain_array_on_random_work);
}
