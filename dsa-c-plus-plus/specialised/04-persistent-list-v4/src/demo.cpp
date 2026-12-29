/** Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. */
#include <iostream>
#include <string>

#include "child.hpp"
#include "costs.hpp"
#include "mixed.hpp"
#include "persistent_list.hpp"

using Letter = PersistentList<std::string>;

/** A line and who has written it: a type of our own. */
struct Line {
    std::string text;
    std::string author;
};

static void show(const char *name, const Letter &letter) {
    std::cout << "  " << name;
    for (const Letter::Node *node = letter.head(); node != nullptr; node = node->next.get()) {
        std::cout << (node == letter.head() ? "" : " / ") << node->value;
    }
    std::cout << '\n';
}

/** How many nodes the new list shares with the old one: they are at the end of both. */
static int shared(const Letter &old_list, const Letter &new_list) {
    const Letter::Node *a = old_list.head(), *b = new_list.head();
    int left = new_list.size();
    for (int i = old_list.size(); i > new_list.size(); i--) {
        a = a->next.get();
    }
    for (; left > old_list.size(); left--) {
        b = b->next.get();
    }
    for (; a != b; left--) {
        a = a->next.get();
        b = b->next.get();
    }
    return left;
}

static int made(const Letter &old_list, const Letter &new_list) {
    return new_list.size() - shared(old_list, new_list);
}

static void change_the_last_of_a_million() {
    PersistentList<int> list;
    for (int i = 0; i < 1000000; i++) {
        list = list.with_first(i);
    }
    std::cout << list.with(999999, 0).size() << '\n';
}

int main() {
    std::cout << "Going back to yesterday\n";
    std::cout << "  a letter is changed again and again, and we want to be able to go back to every earlier state\n";
    std::cout << "  a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines\n";

    std::cout << "\nA list that never changes\n";
    Letter first = Letter().with_first("Yours, Ann").with_first("how are you?").with_first("Dear Ben,");
    std::cout << "  so never change a list, but make a new one that uses as much as it can of the old one\n";
    show("first:  ", first);

    std::cout << "\nOne more line at the front\n";
    Letter second = first.with_first("Monday");
    show("second: ", second);
    std::cout << "  1 new node leads to the old first one: " << made(first, second) << " made, " << shared(first, second) << " shared\n";
    show("first:  ", first);
    std::cout << "  it does not even know that there is one more node in front of it\n";

    std::cout << "\nChanging a line\n";
    Letter third = second.with(2, "come to tea!");
    show("third:  ", third);
    std::cout << "  the new line needs a new node, and the node before it must lead to the new one, so it is made again too\n";
    std::cout << "  and so on up to the front: " << made(second, third) << " made, " << shared(second, third) << " shared, the one behind the change\n";

    std::cout << "\nTaking a line out, and putting one in\n";
    Letter fourth = third.without(0);
    show("fourth: ", fourth);
    std::cout << "  the first line is taken out: " << made(third, fourth) << " made, all others shared\n";
    Letter fifth = fourth.with_inserted(2, "Bring Cat!");
    show("fifth:  ", fifth);
    std::cout << "  one more line at place 2: " << made(fourth, fifth) << " made, " << shared(fourth, fifth) << " shared\n";

    std::cout << "\nEverything is still there\n";
    show("first:  ", first);
    show("second: ", second);
    show("third:  ", third);
    std::cout << "  to undo a change is just to take the list before it, and that takes no time at all\n";
    std::cout << "  each node counts how many lead to it, and with 0 it is removed\n";

    std::cout << "\nAny type of value\n";
    PersistentList<Line> lines = PersistentList<Line>().with_first({"Yours", "Ann"}).with_first({"Hello!", "Ben"});
    PersistentList<Line> changed = lines.with(0, {"Hello you!", "Cat"});
    std::cout << "  PersistentList<Line>: " << lines.get(0).text << " by " << lines.get(0).author << ", then " << changed.get(0).text << " by "
              << changed.get(0).author << '\n';

    std::cout << "\nHow deep the calls go\n";
    std::cout << "  changing the last of 1,000,000 lines: " << run_in_child(change_the_last_of_a_million) << ", one waiting call for each node\n";
    std::cout << "  a loop has no such limit, so long lists are changed with loops\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long costs[n];
    mixed_order(order, n);
    Letter big;
    for (int i = 0; i < n; i++) {
        big = big.with_first("line");
    }
    for (int i = 0; i < n; i++) {
        costs[i] = made(big, big.with(order[i], "new"));
    }
    print_costs("1,000 lines, and each is changed once", costs, n, "nodes made");
    std::cout << "  a full copy would make 1,000 each time, so a change near the front is nearly free\n";
    std::cout << "  with_first and without_first: always O(1)\n";
    std::cout << "  get, with, with_inserted and without: best O(1) at the front, average and worst O(n)\n";
    std::cout << "  space: O(n) for the first list, and for each change only the nodes that it makes\n";
    std::cout << "  and O(n) of call stack while a node at the end is changed\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
