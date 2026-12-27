/** Every behaviour the hash table must have, including its edge cases. */
#include <random>
#include <unordered_map>

#include "check.hpp"
#include "open_hash_table.hpp"

using Table = OpenHashTable<std::string, std::string>;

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

static void probing_goes_round_the_end() {
    Table table;
    for (const char *key : {"OWL3", "SUN3", "RED0"}) {      /* all at home in slot 7 */
        CHECK_EQ(table.home_of(key), 7);
        CHECK(table.put(key, key));
    }
    CHECK_EQ(table.slot(7).key, "OWL3");
    CHECK_EQ(table.slot(0).key, "SUN3");
    CHECK_EQ(table.slot(1).key, "RED0");
    CHECK_EQ(value_of(table, "RED0"), "RED0");
}

static void a_marker_keeps_later_keys_reachable_and_is_used_again() {
    Table table;
    table.put("AaAa", "1");
    table.put("AaBB", "2");
    table.put("BBAa", "3");
    CHECK(table.remove("AaBB"));
    CHECK_EQ(value_of(table, "BBAa"), "3");
    int marked = (table.home_of("AaAa") + 1) % 8;
    CHECK(table.slot(marked).state == State::LEFT);
    CHECK(!table.put("BBAa", "again"));
    CHECK(table.slot(marked).state == State::LEFT);
    CHECK(table.put("BBBB", "4"));
    CHECK_EQ(table.slot(marked).key, "BBBB");
}

static void coming_and_going_forever_needs_no_more_room() {
    Table table;
    for (int i = 0; i < 5000; i++) {
        table.put(std::to_string(i), "v");
        CHECK(table.remove(std::to_string(i)));
    }
    CHECK_EQ(table.capacity(), 8);
    CHECK_EQ(table.size(), 0);
}

static void it_behaves_like_an_unordered_map_on_random_work() {
    std::mt19937 random(41);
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
    RUN(probing_goes_round_the_end);
    RUN(a_marker_keeps_later_keys_reachable_and_is_used_again);
    RUN(coming_and_going_forever_needs_no_more_room);
    RUN(it_behaves_like_an_unordered_map_on_random_work);
}
