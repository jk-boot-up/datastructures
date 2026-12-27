/** Every behaviour the cuckoo hash table must have, including its edge cases. */
#include <random>
#include <unordered_map>

#include "check.hpp"
#include "cuckoo_hash_table.hpp"

using Table = CuckooHashTable<std::string, std::string>;

static std::string value_of(const Table &table, const std::string &key) {
    const std::string *value = table.get(key);
    return value == nullptr ? "" : *value;
}

static void an_empty_table_has_nothing() {
    Table table;
    CHECK(table.get("a") == nullptr);
    CHECK(!table.remove("a"));
    CHECK_EQ(table.size(), 0);
}

static void an_entry_pushed_out_goes_to_its_other_slot() {
    Table table;
    table.put("Ann", "1");
    table.put("Dan", "2");
    CHECK_EQ(table.slot(0, table.slot_of(0, "Dan")).key, "Dan");
    CHECK_EQ(table.slot(1, table.slot_of(1, "Ann")).key, "Ann");
    CHECK_EQ(value_of(table, "Ann"), "1");
}

static void three_keys_with_the_same_two_slots_make_it_grow() {
    Table table;
    for (const char *key : {"Cat", "Leo", "Ida"}) {
        table.put(key, key);
    }
    CHECK_EQ(table.capacity(), 32);         /* at 16 the three still share both slots */
    for (const char *key : {"Cat", "Leo", "Ida"}) {
        CHECK_EQ(value_of(table, key), key);
    }
}

static void a_third_key_with_one_hash_is_refused_and_nothing_is_lost() {
    Table table;
    table.put("AaAa", "1");
    table.put("AaBB", "2");
    CHECK_THROWS(table.put("BBBB", "3"), std::length_error);
    CHECK_EQ(value_of(table, "AaAa"), "1");
    CHECK_EQ(value_of(table, "AaBB"), "2");
    CHECK_EQ(table.size(), 2);
    CHECK(!table.put("AaAa", "again"));
}

static void it_behaves_like_an_unordered_map_on_random_work() {
    std::mt19937 random(43);
    std::unordered_map<std::string, std::string> expected;
    Table table;
    for (int i = 0; i < 8000; i++) {
        std::string key = "k" + std::to_string(random() % 400);
        if (random() % 2 == 0) {
            CHECK_EQ(table.put(key, std::to_string(i)), expected.count(key) == 0);
            expected[key] = std::to_string(i);
        } else {
            CHECK_EQ(table.remove(key), expected.erase(key) == 1);
        }
        std::string probe = "k" + std::to_string(random() % 400);
        CHECK_EQ(value_of(table, probe), expected.count(probe) == 0 ? "" : expected[probe]);
        CHECK_EQ(table.size(), static_cast<int>(expected.size()));
    }
}

void run_tests() {
    RUN(an_empty_table_has_nothing);
    RUN(an_entry_pushed_out_goes_to_its_other_slot);
    RUN(three_keys_with_the_same_two_slots_make_it_grow);
    RUN(a_third_key_with_one_hash_is_refused_and_nothing_is_lost);
    RUN(it_behaves_like_an_unordered_map_on_random_work);
}
