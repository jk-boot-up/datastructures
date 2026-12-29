/** Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. */
#include <stdio.h>
#include <stdlib.h>

#include "child.h"
#include "costs.h"
#include "mixed.h"
#include "persistent_list.h"

/** A line and who has written it: a type of our own. */
typedef struct {
    const char *text;
    const char *author;
} Line;

/** Stops the demo when there is no memory. */
static void check(Status status) {
    if (status != STATUS_OK) {
        printf("no memory\n");
        exit(1);
    }
}

static void show(const char *name, const PersistentList *letter) {
    printf("  %s", name);
    for (const struct node *node = letter->head; node != NULL; node = node->next) {
        printf("%s%s", node == letter->head ? "" : " / ", (const char *) node->value);
    }
    printf("\n");
}

/** How many nodes the new list shares with the old one: they are at the end of both. */
static int shared(const PersistentList *old_list, const PersistentList *new_list) {
    const struct node *a = old_list->head, *b = new_list->head;
    int left = new_list->size;
    for (int i = old_list->size; i > new_list->size; i--) {
        a = a->next;
    }
    for (; left > old_list->size; left--) {
        b = b->next;
    }
    for (; a != b; left--) {
        a = a->next;
        b = b->next;
    }
    return left;
}

static int made(const PersistentList *old_list, const PersistentList *new_list) {
    return new_list->size - shared(old_list, new_list);
}

/** Puts a value in front of a list, and forgets the list before. */
static void put_first(PersistentList *list, const char *value) {
    PersistentList longer;
    check(with_first(list, value, &longer));
    release(list);
    *list = longer;
}

static void change_the_last_of_a_million(void) {
    PersistentList list, changed;
    create(&list);
    for (int i = 0; i < 1000000; i++) {
        put_first(&list, "a line");
    }
    check(with_value(&list, 999999, "another line", &changed));
    printf("%d\n", changed.size);
}

int main(void) {
    PersistentList first, second, third, fourth, fifth;
    printf("Going back to yesterday\n");
    printf("  a letter is changed again and again, and we want to be able to go back to every earlier state\n");
    printf("  a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines\n");

    printf("\nA list that never changes\n");
    create(&first);
    put_first(&first, "Yours, Ann");
    put_first(&first, "how are you?");
    put_first(&first, "Dear Ben,");
    printf("  so never change a list, but make a new one that uses as much as it can of the old one\n");
    show("first:  ", &first);

    printf("\nOne more line at the front\n");
    check(with_first(&first, "Monday", &second));
    show("second: ", &second);
    printf("  1 new node leads to the old first one: %d made, %d shared\n", made(&first, &second), shared(&first, &second));
    show("first:  ", &first);
    printf("  it does not even know that there is one more node in front of it\n");

    printf("\nChanging a line\n");
    check(with_value(&second, 2, "come to tea!", &third));
    show("third:  ", &third);
    printf("  the new line needs a new node, and the node before it must lead to the new one, so it is made again too\n");
    printf("  and so on up to the front: %d made, %d shared, the one behind the change\n", made(&second, &third), shared(&second, &third));

    printf("\nTaking a line out, and putting one in\n");
    check(without(&third, 0, &fourth));
    show("fourth: ", &fourth);
    printf("  the first line is taken out: %d made, all others shared\n", made(&third, &fourth));
    check(with_inserted(&fourth, 2, "Bring Cat!", &fifth));
    show("fifth:  ", &fifth);
    printf("  one more line at place 2: %d made, %d shared\n", made(&fourth, &fifth), shared(&fourth, &fifth));

    printf("\nEverything is still there\n");
    show("first:  ", &first);
    show("second: ", &second);
    show("third:  ", &third);
    printf("  to undo a change is just to take the list before it, and that takes no time at all\n");
    printf("  each node counts how many lead to it, and with 0 it is freed\n");
    release(&first);
    release(&second);
    release(&third);
    release(&fourth);
    release(&fifth);

    printf("\nAny type of value\n");
    static const Line YOURS = {"Yours", "Ann"}, HELLO = {"Hello!", "Ben"}, HELLO_YOU = {"Hello you!", "Cat"};
    PersistentList empty, one, lines, changed;
    create(&empty);
    check(with_first(&empty, &YOURS, &one));
    check(with_first(&one, &HELLO, &lines));
    check(with_value(&lines, 0, &HELLO_YOU, &changed));
    const Line *before = get(&lines, 0), *after = get(&changed, 0);
    printf("  a list of structs: %s by %s, then %s by %s\n", before->text, before->author, after->text, after->author);
    release(&one);
    release(&lines);
    release(&changed);

    printf("\nHow deep the calls go\n");
    printf("  changing the last of 1,000,000 lines: %s, one waiting call for each node\n", run_in_child(change_the_last_of_a_million));
    printf("  a loop has no such limit, so long lists are changed with loops\n");

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int order[N];
    static long costs[N];
    PersistentList big, changed_big;
    mixed_order(order, N);
    create(&big);
    for (int i = 0; i < N; i++) {
        put_first(&big, "line");
    }
    for (int i = 0; i < N; i++) {
        check(with_value(&big, order[i], "new", &changed_big));
        costs[i] = made(&big, &changed_big);
        release(&changed_big);
    }
    release(&big);
    print_costs("1,000 lines, and each is changed once", costs, N, "nodes made");
    printf("  a full copy would make 1,000 each time, so a change near the front is nearly free\n");
    printf("  with_first and without_first: always O(1)\n");
    printf("  get, with_value, with_inserted and without: best O(1) at the front, average and worst O(n)\n");
    printf("  space: O(n) for the first list, and for each change only the nodes that it makes\n");
    printf("  and O(n) of call stack while a node at the end is changed\n");
    printf("  already in C: nothing\n");
    return 0;
}
