/** Follows the guest list at a party door: in or not, no name twice, and two lists made into one. */
#include <iostream>

#include "costs.hpp"
#include "hash_set.hpp"

using Names = HashSet<std::string>;

/** An invited guest: a type of our own, with == and a hash that uses the same members. */
struct Guest {
    std::string name;
    std::string street;

    bool operator==(const Guest &) const = default;
};

static unsigned hash_of(const Guest &g) {
    return 31 * hash_of(g.name) + hash_of(g.street);
}

static void show(const char *label, const Names &names, const char *end = "\n") {
    std::cout << "  " << label << '{';
    const char *comma = "";
    for (int b = 0; b < names.capacity(); b++) {
        for (const Names::Node *node = names.chain(b); node != nullptr; node = node->next) {
            std::cout << comma << node->element;
            comma = ", ";
        }
    }
    std::cout << '}' << end;
}

/** The comparisons one question needs: the names in the chain up to the one sought, or all of them. */
static int comparisons(const Names &names, const std::string &name) {
    int n = 0;
    for (const Names::Node *node = names.chain(names.bucket_of(name)); node != nullptr; node = node->next) {
        n++;
        if (node->element == name) {
            break;
        }
    }
    return n;
}

static void ask(const Names &names, const std::string &name) {
    int n = comparisons(names, name);
    std::cout << "  contains(" << name << ") = " << names.contains(name) << ": " << n << " comparison" << (n == 1 ? "\n" : "s\n");
}

static std::string invited(int i) {
    return "guest " + std::to_string(i);
}

static std::string stranger(int i) {
    return "stranger " + std::to_string(i);
}

/** One of 1,024 different names that all have the same hash: "Aa" and "BB" count the same. */
static std::string unlucky(int i) {
    std::string s;
    for (int bit = 0; bit < 10; bit++) {
        s += (i >> bit) % 2 == 0 ? "Aa" : "BB";
    }
    return s;
}

static void costs(const char *what, const Names &names, std::string (*name)(int), int n) {
    static long looks[1024];
    for (int i = 0; i < n; i++) {
        looks[i] = comparisons(names, name(i));
    }
    print_costs(what, looks, n, "comparisons");
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "A queue at the door\n";
    std::cout << "  1,000 names on paper, and each guest waits while the list is read: 500.5 names on average\n";
    std::cout << "  someone who is not invited waits longest, for all 1,000\n";

    std::cout << "\nIs this name in?\n";
    Names family;
    for (const char *name : {"Ann", "Ben", "Cat", "Dan"}) {
        family.add(name);
    }
    show("the family's list: ", family);
    std::cout << "  the order comes from the hashes, not from who was written down first\n";
    ask(family, "Cat");
    ask(family, "Zoe");

    std::cout << "\nNever in twice\n";
    std::cout << "  add(Ann) = " << family.add("Ann") << ", because Ann is in already, and there are still " << family.size() << " names\n";
    std::cout << "  add(Eve) = " << family.add("Eve");
    std::cout << ", and now there are " << family.size() << '\n';
    std::cout << "  remove(Dan) = " << family.remove("Dan");
    std::cout << ", and remove(Dan) again = " << family.remove("Dan") << '\n';

    std::cout << "\nTwo lists, one party\n";
    Names friends, everyone, on_both;
    for (const char *name : {"Cat", "Eve", "Fay", "Gus"}) {
        friends.add(name);
    }
    show("family: ", family);
    show("friends: ", friends);
    everyone.add_all(family);
    everyone.add_all(friends);
    show("union, for the invitations: ", everyone, ", with nobody invited twice\n");
    on_both.add_common(family, friends);
    show("intersection, on both lists: ", on_both);

    std::cout << "\nAny element with a hash\n";
    HashSet<Guest> guests;
    guests.add({"Ann", "Mill Lane"});
    guests.add({"Ann", "High Street"});
    std::cout << "  HashSet<Guest> holds " << guests.size() << " guests called Ann, from different streets\n";
    std::cout << "  contains(Ann from Mill Lane) = " << guests.contains({"Ann", "Mill Lane"}) << '\n';
    std::cout << "  Guest has its own hash_of and ==, and both use the name and the street\n";

    std::cout << "\nGood days and bad days\n";
    Names fair, piled;
    for (int i = 0; i < 1000; i++) {
        fair.add(invited(i));
    }
    for (int i = 0; i < 1024; i++) {
        piled.add(unlucky(i));
    }
    costs("1,000 guests, asking for one who is in", fair, invited, 1000);
    costs("1,000 guests, asking for one who is not", fair, stranger, 1000);
    costs("1,024 names chosen to have one hash", piled, unlucky, 1024);
    std::cout << "  contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average\n";
    std::cout << "  call stack: one call for each node of a chain, up to 1,024 deep on the unlucky list\n";
    std::cout << "  space: O(n), one node for each name\n";
    std::cout << "  already in C++: std::unordered_set\n";
    return 0;
}
