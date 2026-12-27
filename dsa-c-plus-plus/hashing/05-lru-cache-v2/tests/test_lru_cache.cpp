/** Every behaviour the cache must have, including its edge cases. */
#include <algorithm>
#include <random>
#include <vector>

#include "check.hpp"
#include "lru_cache.hpp"

using Cache = LruCache<std::string, std::string>;

/** The keys from newest to oldest, and a check that the line is the same read backwards. */
static std::string order(const Cache &cache) {
    std::string s;
    const Cache::Entry *previous = nullptr;
    for (const Cache::Entry *entry = cache.newest(); entry != nullptr; entry = entry->older) {
        CHECK(entry->newer == previous);
        s += entry->key + " ";
        previous = entry;
    }
    return s;
}

static std::string value_of(Cache &cache, const std::string &key) {
    const std::string *value = cache.get(key);
    return value == nullptr ? "" : *value;
}

static void a_miss_gives_nothing() {
    Cache cache(2);
    CHECK(cache.get("a") == nullptr);
    CHECK_EQ(order(cache), "");
    CHECK_THROWS(Cache(0), std::invalid_argument);
}

static void the_least_recently_used_entry_is_dropped() {
    Cache cache(2);
    cache.put("a", "1");
    cache.put("b", "2");
    CHECK_EQ(value_of(cache, "a"), "1");
    cache.put("c", "3");
    CHECK(cache.get("b") == nullptr);
    CHECK_EQ(order(cache), "c a ");
    CHECK_EQ(cache.size(), 2);
}

static void replacing_a_value_uses_the_entry_and_drops_nothing() {
    Cache cache(2);
    cache.put("a", "1");
    cache.put("b", "2");
    cache.put("a", "again");
    CHECK_EQ(order(cache), "a b ");
    cache.put("c", "3");
    CHECK_EQ(value_of(cache, "a"), "again");
}

static void a_cache_for_one_works() {
    Cache cache(1);
    cache.put("a", "1");
    cache.put("b", "2");
    CHECK_EQ(value_of(cache, "b"), "2");
    CHECK_EQ(order(cache), "b ");
}

static void it_agrees_with_a_plain_vector_on_random_work() {
    std::mt19937 random(53);
    std::vector<std::pair<std::string, std::string>> expected;      /* newest first */
    Cache cache(20);
    for (int i = 0; i < 8000; i++) {
        std::string key = "k" + std::to_string(random() % 40);
        auto it = std::find_if(expected.begin(), expected.end(), [&](const auto &e) { return e.first == key; });
        if (random() % 2 == 0) {
            if (it != expected.end()) {
                expected.erase(it);
            } else if (expected.size() == 20) {
                expected.pop_back();
            }
            expected.insert(expected.begin(), {key, std::to_string(i)});
            cache.put(key, std::to_string(i));
        } else {
            CHECK_EQ(value_of(cache, key), it == expected.end() ? "" : it->second);
            if (it != expected.end()) {
                std::rotate(expected.begin(), it, it + 1);
            }
        }
        std::string s;
        for (const auto &e : expected) {
            s += e.first + " ";
        }
        CHECK_EQ(order(cache), s);
    }
}

void run_tests() {
    RUN(a_miss_gives_nothing);
    RUN(the_least_recently_used_entry_is_dropped);
    RUN(replacing_a_value_uses_the_entry_and_drops_nothing);
    RUN(a_cache_for_one_works);
    RUN(it_agrees_with_a_plain_vector_on_random_work);
}
