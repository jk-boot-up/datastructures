/** Every behaviour the hash table must have, including its edge cases. */
#include <random>
#include <unordered_map>

#include "chained_hash_table.hpp"
#include "check.hpp"

using Table = ChainedHashTable<std::string, std::string>;

static std::string value_of(const Table &table, const std::string &key) {
    const std::string *value = table.get(key);
    return value == nullptr ? "" : *value;
}

static void an_empty_table_has_nothing() {
    Table table;
    CHECK(table.get("a") == nullptr);
    CHECK(!table.remove("a"));
    CHECK_EQ(table.size(), 0);
    CHECK_EQ(table.capacity(), 8);
}

static void putting_the_same_key_again_replaces_the_value() {
    Table table;
    CHECK(table.put("a", "1"));
    CHECK(!table.put("a", "2"));
    CHECK_EQ(value_of(table, "a"), "2");
    CHECK_EQ(table.size(), 1);
}

static void any_node_of_a_chain_can_be_removed() {
    const std::string same_hash[] = {"AaAa", "AaBB", "BBAa", "BBBB"};
    for (int gone = 0; gone < 4; gone++) {
        Table table;
        for (const std::string &key : same_hash) {
            table.put(key, key);
        }
        CHECK_EQ(table.bucket_of(same_hash[0]), table.bucket_of(same_hash[gone]));
        CHECK(table.remove(same_hash[gone]));
        for (int i = 0; i < 4; i++) {
            CHECK_EQ(value_of(table, same_hash[i]), i == gone ? "" : same_hash[i]);
        }
    }
}

static void it_grows_when_three_quarters_full() {
    Table table;
    for (int i = 0; i < 6; i++) {
        table.put("k" + std::to_string(i), "v");
    }
    table.put("k0", "again");
    CHECK_EQ(table.capacity(), 8);
    table.put("k6", "v");
    CHECK_EQ(table.capacity(), 16);
    for (int i = 0; i < 7; i++) {
        CHECK_EQ(value_of(table, "k" + std::to_string(i)), i == 0 ? "again" : "v");
    }
}

static void it_behaves_like_an_unordered_map_on_random_work() {
    std::mt19937 random(37);
    std::unordered_map<std::string, std::string> expected;
    Table table;
    for (int i = 0; i < 8000; i++) {
        std::string key = "k" + std::to_string(random() % 400);
        if (random() % 3 > 0) {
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
    RUN(putting_the_same_key_again_replaces_the_value);
    RUN(any_node_of_a_chain_can_be_removed);
    RUN(it_grows_when_three_quarters_full);
    RUN(it_behaves_like_an_unordered_map_on_random_work);
}
