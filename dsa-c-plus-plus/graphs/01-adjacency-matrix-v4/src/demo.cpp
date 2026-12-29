/** Follows five friends, who knows whom, and how a piece of news travels between them. */
#include <iostream>
#include <string>

#include "adjacency_matrix.hpp"

using Group = AdjacencyMatrix<std::string>;

enum { ANN, BEN, CAT, DAN, EVE };

/** Somebody in the group: a type of our own. */
struct Person {
    std::string name;
    std::string town;
};

static std::ostream &operator<<(std::ostream &out, const Person &person) {
    return out << person.name << " from " << person.town;
}

static void show(const Group &group) {
    std::cout << "       ";
    for (int b = 0; b < group.size(); b++) {
        std::cout << ' ' << group.vertex(b);
    }
    for (int a = 0; a < group.size(); a++) {
        std::cout << "\n    " << group.vertex(a);
        for (int b = 0; b < group.size(); b++) {
            std::cout << "   " << (group.has_edge(a, b) ? 'x' : '.');
        }
    }
    std::cout << '\n';
}

static void print_names(const Group &group, const int *numbers, int n) {
    for (int i = 0; i < n; i++) {
        std::cout << (i == 0 ? "" : ", ") << group.vertex(numbers[i]);
    }
    std::cout << '\n';
}

int main() {
    int found[5];
    std::cout << "Who knows whom\n";
    Group group(5);
    for (const char *name : {"Ann", "Ben", "Cat", "Dan", "Eve"}) {
        group.add_vertex(name);
    }
    group.add_edge(ANN, BEN);
    group.add_edge(ANN, CAT);
    group.add_edge(BEN, CAT);
    group.add_edge(CAT, DAN);
    std::cout << "  five people, with a row and a column for each, and an x where two know each other\n";
    show(group);

    std::cout << "\nOne look is enough\n";
    std::cout << "  does Ann know Cat? row Ann, column Cat: " << (group.has_edge(ANN, CAT) ? "yes" : "no") << '\n';
    std::cout << "  does Ben know Dan? row Ben, column Dan: " << (group.has_edge(BEN, DAN) ? "yes" : "no") << '\n';
    std::cout << "  one look each, however many people there are\n";

    std::cout << "\nEvery x is there twice\n";
    group.add_edge(DAN, EVE);
    std::cout << "  Dan meets Eve, so there is an x in row Dan and one in row Eve\n";
    show(group);
    std::cout << "  one half of the table is the mirror image of the other\n";

    std::cout << "\nAll friends of one\n";
    int n = group.neighbours(CAT, found);
    std::cout << "  Cat knows ";
    print_names(group, found, n);
    std::cout << "  to find them, the whole row is read: " << group.size() << " looks for " << n << " friends\n";

    std::cout << "\nHow news travels\n";
    n = group.reachable_from(ANN, found);
    std::cout << "  Ann hears some news, and everybody tells it on: ";
    print_names(group, found, n);
    std::cout << "  always on to somebody who has not heard it, and one step back when there is nobody\n";
    std::cout << "  each row is read once: " << n * group.size() << " looks\n";
    group.remove_edge(CAT, DAN);
    n = group.reachable_from(ANN, found);
    std::cout << "  Cat and Dan fall out, and now it only gets to ";
    print_names(group, found, n);

    std::cout << "\nAny type of vertex\n";
    AdjacencyMatrix<Person> people(2);
    people.add_vertex({"Ann", "Oslo"});
    people.add_vertex({"Ben", "Rome"});
    people.add_edge(0, 1);
    people.neighbours(0, found);
    std::cout << "  AdjacencyMatrix<Person>: " << people.vertex(0) << " knows " << people.vertex(found[0]) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int many = 1000;
    static int all[many];
    Group town(many);
    for (int i = 0; i < many; i++) {
        town.add_vertex("person " + std::to_string(i));
    }
    for (int i = 0; i < many; i++) {
        for (int k = 1; k <= 5; k++) {
            town.add_edge(i, (i + k) % many);           /* with those five before and five after: ten friends */
        }
    }
    int friends = town.neighbours(0, all);
    std::cout << "  1,000 people with " << friends << " friends each: do these two know each other? always 1 look\n";
    std::cout << "  all friends of one: always 1,000 looks, also for somebody without friends\n";
    std::cout << "  news that gets to everybody: " << town.reachable_from(0, all) / 1000 << ",000,000 looks\n";
    std::cout << "  call stack: one call for each person on the way, 1,000 deep here, for a way through everybody\n";
    std::cout << "  has_edge, add_edge and remove_edge: O(1), always\n";
    std::cout << "  neighbours: O(n), and reachable_from: O(n squared), for n people\n";
    std::cout << "  space: O(n squared), 1,000,000 cells here, and only " << friends << ",000 of them have an x\n";
    std::cout << "  good for a small group where many know each other, and bad for a whole country\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
