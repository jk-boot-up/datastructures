/** Every behaviour the hash set must have, including its edge cases. */
#include <initializer_list>
#include <random>
#include <unordered_set>

#include "check.hpp"
#include "hash_set.hpp"

using Set = HashSet<std::string>;

static void fill(Set &set, std::initializer_list<const char *> names) {
    for (const char *name : names) {
        CHECK(set.add(name));
    }
}

static void holds_exactly(const Set &set, std::initializer_list<const char *> names) {
    CHECK_EQ(set.size(), static_cast<int>(names.size()));
    for (const char *name : names) {
        CHECK(set.contains(name));
    }
}

static void an_empty_set_holds_nothing() {
    Set set;
    CHECK(!set.contains("a"));
    CHECK(!set.remove("a"));
    CHECK_EQ(set.size(), 0);
}

static void an_element_is_never_in_twice() {
    Set set;
    fill(set, {"a", "b"});
    CHECK(!set.add("a"));
    holds_exactly(set, {"a", "b"});
    CHECK(set.remove("a"));
    CHECK(!set.contains("a"));
    CHECK(set.add("a"));
}

static void any_element_of_a_chain_can_be_removed() {
    const std::string same_hash[] = {"AaAa", "AaBB", "BBAa", "BBBB"};
    for (const std::string &gone : same_hash) {
        Set set;
        for (const std::string &name : same_hash) {
            set.add(name);
        }
        CHECK(set.remove(gone));
        for (const std::string &name : same_hash) {
            CHECK_EQ(set.contains(name), name != gone);
        }
    }
}

static void union_and_intersection_leave_both_sets_alone() {
    Set a, b, either, both, none;
    fill(a, {"a", "b", "c"});
    fill(b, {"b", "c", "d", "e"});
    either.add_all(a);
    either.add_all(b);
    both.add_common(a, b);
    none.add_common(a, Set());
    holds_exactly(either, {"a", "b", "c", "d", "e"});
    holds_exactly(both, {"b", "c"});
    holds_exactly(none, {});
    holds_exactly(a, {"a", "b", "c"});
    holds_exactly(b, {"b", "c", "d", "e"});
}

static void it_behaves_like_an_unordered_set_on_random_work() {
    std::mt19937 random(47);
    std::unordered_set<std::string> expected;
    Set set;
    for (int i = 0; i < 8000; i++) {
        std::string name = "k" + std::to_string(random() % 400);
        CHECK_EQ(set.contains(name), expected.count(name) == 1);
        if (random() % 2 == 0) {
            CHECK_EQ(set.add(name), expected.insert(name).second);
        } else {
            CHECK_EQ(set.remove(name), expected.erase(name) == 1);
        }
        CHECK_EQ(set.size(), static_cast<int>(expected.size()));
    }
}

void run_tests() {
    RUN(an_empty_set_holds_nothing);
    RUN(an_element_is_never_in_twice);
    RUN(any_element_of_a_chain_can_be_removed);
    RUN(union_and_intersection_leave_both_sets_alone);
    RUN(it_behaves_like_an_unordered_set_on_random_work);
}
