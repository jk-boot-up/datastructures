/** Every behaviour the list must have, including its edge cases. */
#include <random>
#include <string>
#include <vector>

#include "check.hpp"
#include "persistent_list.hpp"

using List = PersistentList<std::string>;

static List list_of(const std::string &letters) {
    List list;
    for (size_t i = letters.size(); i > 0; i--) {
        list = list.with_first(letters.substr(i - 1, 1));
    }
    return list;
}

static std::string text(const List &list) {
    std::string out;
    for (const List::Node *node = list.head(); node != nullptr; node = node->next.get()) {
        out += node->value;
    }
    CHECK_EQ(static_cast<int>(out.size()), list.size());
    return out;
}

static void every_change_leaves_the_old_list_as_it_was() {
    List list = list_of("abcd");
    CHECK_EQ(text(list.with_first("x")), "xabcd");
    CHECK_EQ(text(list.without_first()), "bcd");
    CHECK_EQ(text(list.with(2, "x")), "abxd");
    CHECK_EQ(text(list.with_inserted(2, "x")), "abxcd");
    CHECK_EQ(text(list.with_inserted(4, "x")), "abcdx");
    CHECK_EQ(text(list.without(2)), "abd");
    CHECK_EQ(text(list.without(3)), "abc");
    CHECK_EQ(text(list), "abcd");
    CHECK_EQ(list.get(2), "c");
}

static void all_nodes_behind_the_change_are_shared() {
    List list = list_of("abcd");
    List longer = list.with_first("x"), changed = list.with(1, "x"), shorter = list.without(0);
    CHECK(longer.head()->next.get() == list.head());
    CHECK(changed.head()->next->next == list.head()->next->next);
    CHECK(changed.head() != list.head());
    CHECK(shorter.head() == list.head()->next.get());
}

static void an_empty_list_can_grow() {
    List empty;
    CHECK_THROWS(empty.without_first(), std::underflow_error);
    CHECK_THROWS(empty.get(0), std::out_of_range);
    CHECK_THROWS(empty.without(0), std::out_of_range);
    CHECK_EQ(text(empty.with_inserted(0, "a")), "a");
    CHECK_EQ(text(empty.with_inserted(0, "a").without(0)), "");
}

static void places_outside_are_refused() {
    List list = list_of("abc");
    CHECK_THROWS(list.get(3), std::out_of_range);
    CHECK_THROWS(list.with(-1, "x"), std::out_of_range);
    CHECK_THROWS(list.with_inserted(4, "x"), std::out_of_range);
}

static void a_long_list_goes_without_deep_calls() {
    List list, copy;
    for (int i = 0; i < 1000000; i++) {
        list = list.with_first("x");
    }
    copy = list;
    list = List();
    CHECK_EQ(copy.size(), 1000000);
    CHECK_EQ(copy.get(999999), "x");
}

static void every_earlier_list_stays_right_in_random_work() {
    std::mt19937 random(94);
    std::vector<List> lists = {List()};
    std::vector<std::string> expected = {""};
    for (int i = 0; i < 2000; i++) {
        size_t from = random() % lists.size();
        List list = lists[from];
        std::string text = expected[from], letter(1, static_cast<char>('a' + random() % 26));
        size_t place = random() % (text.size() + 1);
        int at = static_cast<int>(place);
        if (place == text.size() || random() % 3 == 0) {
            lists.push_back(list.with_inserted(at, letter));
            text.insert(place, letter);
        } else if (random() % 2 == 0) {
            lists.push_back(list.with(at, letter));
            text.replace(place, 1, letter);
        } else {
            lists.push_back(list.without(at));
            text.erase(place, 1);
        }
        expected.push_back(text);
    }
    for (size_t i = 0; i < lists.size(); i++) {
        CHECK_EQ(text(lists[i]), expected[i]);
    }
}

void run_tests() {
    RUN(every_change_leaves_the_old_list_as_it_was);
    RUN(all_nodes_behind_the_change_are_shared);
    RUN(an_empty_list_can_grow);
    RUN(places_outside_are_refused);
    RUN(a_long_list_goes_without_deep_calls);
    RUN(every_earlier_list_stays_right_in_random_work);
}
