/** Every behaviour the skip list must have, including its edge cases. */
#include <map>
#include <random>

#include "check.hpp"
#include "skip_list.hpp"

using List = SkipList<int, std::string>;

static std::string values(const List &list, int level) {
    std::string s;
    for (const List::Node *x = list.head()->forward[level]; x != nullptr; x = x->forward[level]) {
        s += x->value;
    }
    return s;
}

static void an_empty_list_finds_nothing() {
    List list(Coin(1));
    CHECK(list.find(5) == nullptr);
    CHECK(!list.remove(5));
    CHECK_EQ(list.size(), 0);
    CHECK_EQ(list.levels(), 1);
}

static void keys_are_kept_in_order_on_every_level() {
    List list(Coin(1));
    list.insert_with_levels(30, "c", 2);
    list.insert_with_levels(10, "a", 3);
    list.insert_with_levels(20, "b", 1);
    CHECK_EQ(values(list, 0), "abc");
    CHECK_EQ(values(list, 1), "ac");
    CHECK_EQ(values(list, 2), "a");
    CHECK_EQ(*list.find(20), "b");
}

static void a_refused_duplicate_changes_nothing() {
    List list(Coin(1));
    list.insert_with_levels(1, "a", 1);
    CHECK_THROWS(list.insert_with_levels(1, "x", 5), std::invalid_argument);
    CHECK_EQ(list.levels(), 1);
    CHECK_EQ(list.size(), 1);
    CHECK_EQ(*list.find(1), "a");
}

static void removing_unlinks_every_level_and_lowers_the_list() {
    List list(Coin(1));
    list.insert_with_levels(1, "a", 1);
    list.insert_with_levels(2, "b", 4);
    list.insert_with_levels(3, "c", 2);
    CHECK(list.remove(2));
    CHECK_EQ(list.levels(), 2);
    CHECK_EQ(values(list, 0), "ac");
    CHECK_EQ(values(list, 1), "c");
    CHECK(!list.remove(2));
}

static void it_behaves_like_a_map_on_random_work() {
    std::mt19937 random(31);
    std::map<int, std::string> expected;
    List list(Coin(5));
    for (int i = 0; i < 8000; i++) {
        int key = static_cast<int>(random() % 300);
        if (random() % 2 == 0) {
            if (expected.count(key) == 0) {
                list.insert(key, std::to_string(i));
                expected[key] = std::to_string(i);
            }
        } else {
            CHECK_EQ(list.remove(key), expected.erase(key) == 1);
        }
        int probe = static_cast<int>(random() % 300);
        auto it = expected.find(probe);
        const std::string *found = list.find(probe);
        CHECK_EQ(found == nullptr, it == expected.end());
        CHECK(found == nullptr || *found == it->second);
        CHECK_EQ(list.size(), static_cast<int>(expected.size()));
    }
    std::string all;
    for (const auto &entry : expected) {
        all += entry.second;
    }
    CHECK_EQ(values(list, 0), all);
}

static void an_unlucky_coin_builds_a_plain_list() {
    List list(Coin(0));
    for (int i = 0; i < 20; i++) {
        CHECK_EQ(list.insert(i, "s"), 1);
    }
    CHECK_EQ(list.levels(), 1);
}

void run_tests() {
    RUN(an_empty_list_finds_nothing);
    RUN(keys_are_kept_in_order_on_every_level);
    RUN(a_refused_duplicate_changes_nothing);
    RUN(removing_unlinks_every_level_and_lowers_the_list);
    RUN(it_behaves_like_a_map_on_random_work);
    RUN(an_unlucky_coin_builds_a_plain_list);
}
