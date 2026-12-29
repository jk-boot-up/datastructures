/** Follows five friends, who knows whom, and how a piece of news travels between them. */
#include <stdio.h>

#include "adjacency_matrix.h"

enum { ANN, BEN, CAT, DAN, EVE, FRIENDS };

/** Somebody in the group: a type of our own. */
typedef struct {
    const char *name;
    const char *town;
} Person;

static const char *name_of(const AdjacencyMatrix *group, int number) {
    return group->vertices[number];
}

static void show(const AdjacencyMatrix *group) {
    printf("       ");
    for (int b = 0; b < group->size; b++) {
        printf(" %s", name_of(group, b));
    }
    for (int a = 0; a < group->size; a++) {
        printf("\n    %s", name_of(group, a));
        for (int b = 0; b < group->size; b++) {
            printf("   %c", has_edge(group, a, b) ? 'x' : '.');
        }
    }
    printf("\n");
}

static void print_names(const AdjacencyMatrix *group, const int *numbers, int n) {
    for (int i = 0; i < n; i++) {
        printf("%s%s", i == 0 ? "" : ", ", name_of(group, numbers[i]));
    }
    printf("\n");
}

int main(void) {
    static const char *const NAMES[FRIENDS] = {"Ann", "Ben", "Cat", "Dan", "Eve"};
    int found[FRIENDS], n;
    AdjacencyMatrix group;
    if (create(&group, FRIENDS) != STATUS_OK) {
        return 1;
    }
    printf("Who knows whom\n");
    for (int i = 0; i < FRIENDS; i++) {
        add_vertex(&group, NAMES[i]);
    }
    add_edge(&group, ANN, BEN);
    add_edge(&group, ANN, CAT);
    add_edge(&group, BEN, CAT);
    add_edge(&group, CAT, DAN);
    printf("  five people, with a row and a column for each, and an x where two know each other\n");
    show(&group);

    printf("\nOne look is enough\n");
    printf("  does Ann know Cat? row Ann, column Cat: %s\n", has_edge(&group, ANN, CAT) ? "yes" : "no");
    printf("  does Ben know Dan? row Ben, column Dan: %s\n", has_edge(&group, BEN, DAN) ? "yes" : "no");
    printf("  one look each, however many people there are\n");

    printf("\nEvery x is there twice\n");
    add_edge(&group, DAN, EVE);
    printf("  Dan meets Eve, so there is an x in row Dan and one in row Eve\n");
    show(&group);
    printf("  one half of the table is the mirror image of the other\n");

    printf("\nAll friends of one\n");
    neighbours(&group, CAT, found, &n);
    printf("  Cat knows ");
    print_names(&group, found, n);
    printf("  to find them, the whole row is read: %d looks for %d friends\n", group.size, n);

    printf("\nHow news travels\n");
    reachable_from(&group, ANN, found, &n);
    printf("  Ann hears some news, and everybody tells it on: ");
    print_names(&group, found, n);
    printf("  always on to somebody who has not heard it, and one step back when there is nobody\n");
    printf("  each row is read once: %d looks\n", n * group.size);
    remove_edge(&group, CAT, DAN);
    reachable_from(&group, ANN, found, &n);
    printf("  Cat and Dan fall out, and now it only gets to ");
    print_names(&group, found, n);
    destroy(&group);

    printf("\nAny type of vertex\n");
    static const Person OSLO_ANN = {"Ann", "Oslo"}, ROME_BEN = {"Ben", "Rome"};
    AdjacencyMatrix people;
    if (create(&people, 2) != STATUS_OK) {
        return 1;
    }
    add_vertex(&people, &OSLO_ANN);
    add_vertex(&people, &ROME_BEN);
    add_edge(&people, 0, 1);
    neighbours(&people, 0, found, &n);
    const Person *one = people.vertices[0], *other = people.vertices[found[0]];
    printf("  a graph of structs: %s from %s knows %s from %s\n", one->name, one->town, other->name, other->town);
    destroy(&people);

    printf("\nGood days and bad days\n");
    enum { MANY = 1000 };
    static int all[MANY];
    AdjacencyMatrix town;
    if (create(&town, MANY) != STATUS_OK) {
        return 1;
    }
    for (int i = 0; i < MANY; i++) {
        add_vertex(&town, "somebody");
    }
    for (int i = 0; i < MANY; i++) {
        for (int k = 1; k <= 5; k++) {
            add_edge(&town, i, (i + k) % MANY);         /* with those five before and five after: ten friends */
        }
    }
    int friends;
    neighbours(&town, 0, all, &friends);
    reachable_from(&town, 0, all, &n);
    destroy(&town);
    printf("  1,000 people with %d friends each: do these two know each other? always 1 look\n", friends);
    printf("  all friends of one: always 1,000 looks, also for somebody without friends\n");
    printf("  news that gets to everybody: %d,000,000 looks\n", n / 1000);
    printf("  call stack: one call for each person on the way, 1,000 deep here, for a way through everybody\n");
    printf("  has_edge, add_edge and remove_edge: O(1), always\n");
    printf("  neighbours: O(n), and reachable_from: O(n squared), for n people\n");
    printf("  space: O(n squared), 1,000,000 cells here, and only %d,000 of them have an x\n", friends);
    printf("  good for a small group where many know each other, and bad for a whole country\n");
    printf("  already in C: nothing\n");
    return 0;
}
