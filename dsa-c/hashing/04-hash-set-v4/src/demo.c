/** Follows the guest list at a party door: in or not, no name twice, and two lists made into one. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "hash_set.h"

/** An invited guest: a type of our own, with a hash and a comparison that use the same members. */
typedef struct {
    const char *name;
    const char *street;
} Guest;

static unsigned hash_guest(const void *element) {
    const Guest *g = element;
    return 31 * hash_string(g->name) + hash_string(g->street);
}

static int equal_guests(const void *a, const void *b) {
    const Guest *x = a, *y = b;
    return strcmp(x->name, y->name) == 0 && strcmp(x->street, y->street) == 0;
}

static void open_list(HashSet *names, const char *const *first, int n) {
    create(names, hash_string, equal_strings);
    for (int i = 0; i < n; i++) {
        add(names, first[i]);
    }
}

static void show(const char *label, const HashSet *names) {
    printf("  %s{", label);
    const char *comma = "";
    for (int b = 0; b < names->capacity; b++) {
        for (const struct node *node = names->buckets[b]; node != NULL; node = node->next) {
            printf("%s%s", comma, (const char *) node->element);
            comma = ", ";
        }
    }
    printf("}\n");
}

/** The comparisons one question needs: the names in the chain up to the one sought, or all of them. */
static int comparisons(const HashSet *names, const char *name) {
    int n = 0;
    for (const struct node *node = names->buckets[bucket_of(names, name)]; node != NULL; node = node->next) {
        n++;
        if (strcmp(node->element, name) == 0) {
            break;
        }
    }
    return n;
}

static void ask(const HashSet *names, const char *name) {
    int n = comparisons(names, name);
    printf("  contains %s: %s, after %d comparison%s\n", name, contains(names, name) ? "yes" : "no", n, n == 1 ? "" : "s");
}

static void costs(const char *what, const HashSet *names, const char asked[][21], int n) {
    static long looks[1024];
    for (int i = 0; i < n; i++) {
        looks[i] = comparisons(names, asked[i]);
    }
    print_costs(what, looks, n, "comparisons");
}

int main(void) {
    static const char *FAMILY[] = {"Ann", "Ben", "Cat", "Dan"}, *FRIENDS[] = {"Cat", "Eve", "Fay", "Gus"};
    printf("A queue at the door\n");
    printf("  1,000 names on paper, and each guest waits while the list is read: 500.5 names on average\n");
    printf("  someone who is not invited waits longest, for all 1,000\n");

    printf("\nIs this name in?\n");
    HashSet family;
    open_list(&family, FAMILY, 4);
    show("the family's list: ", &family);
    printf("  the order comes from the hashes, not from who was written down first\n");
    ask(&family, "Cat");
    ask(&family, "Zoe");

    printf("\nNever in twice\n");
    printf("  add Ann: %s, and there are still %d names\n", add(&family, "Ann") == STATUS_ALREADY_IN ? "already in" : "added", family.size);
    add(&family, "Eve");
    printf("  add Eve: now there are %d\n", family.size);
    printf("  take out Dan: %s", take_out(&family, "Dan") == STATUS_OK ? "gone" : "not found");
    printf(", and take out Dan again: %s\n", take_out(&family, "Dan") == STATUS_OK ? "gone" : "not found");

    printf("\nTwo lists, one party\n");
    HashSet friends, everyone, on_both;
    open_list(&friends, FRIENDS, 4);
    open_list(&everyone, NULL, 0);
    open_list(&on_both, NULL, 0);
    show("family: ", &family);
    show("friends: ", &friends);
    add_all(&everyone, &family);
    add_all(&everyone, &friends);
    show("union, for the invitations, with nobody twice: ", &everyone);
    add_common(&on_both, &family, &friends);
    show("intersection, on both lists: ", &on_both);
    destroy(&family);
    destroy(&friends);
    destroy(&everyone);
    destroy(&on_both);

    printf("\nAny element with a hash\n");
    static const Guest MILL = {"Ann", "Mill Lane"}, HIGH = {"Ann", "High Street"};
    HashSet guests;
    create(&guests, hash_guest, equal_guests);
    add(&guests, &MILL);
    add(&guests, &HIGH);
    const Guest asked = {"Ann", "Mill Lane"};
    printf("  a set of structs holds %d guests called Ann, from different streets\n", guests.size);
    printf("  contains Ann from Mill Lane: %s, though it is asked with another struct\n", contains(&guests, &asked) ? "yes" : "no");
    printf("  the set is given a hash function and a comparison, and both use the name and the street\n");
    destroy(&guests);

    printf("\nGood days and bad days\n");
    static char invited[1000][21], stranger[1000][21], unlucky[1024][21];
    HashSet fair, piled;
    open_list(&fair, NULL, 0);
    open_list(&piled, NULL, 0);
    for (int i = 0; i < 1000; i++) {
        snprintf(invited[i], sizeof invited[i], "guest %d", i);
        snprintf(stranger[i], sizeof stranger[i], "stranger %d", i);
        add(&fair, invited[i]);
    }
    for (int i = 0; i < 1024; i++) {        /* "Aa" and "BB" count the same, so all of these have one hash */
        for (int bit = 0; bit < 10; bit++) {
            strcat(unlucky[i], (i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        add(&piled, unlucky[i]);
    }
    costs("1,000 guests, asking for one who is in", &fair, invited, 1000);
    costs("1,000 guests, asking for one who is not", &fair, stranger, 1000);
    costs("1,024 names chosen to have one hash", &piled, unlucky, 1024);
    printf("  contains, add and take out: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average\n");
    printf("  call stack: one call for each node of a chain, up to 1,024 deep on the unlucky list\n");
    printf("  space: O(n), one node for each name\n");
    printf("  already in C: nothing in the standard library\n");
    destroy(&fair);
    destroy(&piled);
    return 0;
}
