/** Follows a phone that keeps the contacts you call most at the top. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "child.h"
#include "costs.h"
#include "mixed.h"
#include "splay_tree.h"

/** A name and a phone number: a type of our own, ordered by the name. */
typedef struct {
    const char *name;
    const char *number;
} Contact;

static int compare_contacts(const void *a, const void *b) {
    return strcmp(((const Contact *) a)->name, ((const Contact *) b)->name);
}

static void print_contact(const void *key, void *comma) {
    const char **before = comma;
    const Contact *contact = key;
    printf("%s%s on %s", *before, contact->name, contact->number);
    *before = ", ";
}

static int compare_names(const void *a, const void *b) {
    return strcmp(a, b);
}

static void open_phone(SplayTree *phone) {
    create(phone, compare_names);
}

/** Writes each part of the tree in brackets: (left key right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%s", (const char *) node->key);
    } else {
        printf("(");
        shape(node->left);
        printf(" %s ", (const char *) node->key);
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const SplayTree *phone) {
    printf("  %s", label);
    shape(phone->root);
    printf("\n");
}

/** The contacts a search looks at: those from the top down to the name, or to where it would be. */
static int looks(const SplayTree *phone, const char *name) {
    int n = 0, c = 1;
    for (const struct node *node = phone->root; node != NULL && c != 0; node = c < 0 ? node->left : node->right) {
        n++;
        c = strcmp(name, node->key);
    }
    return n;
}

static void call_the_end_of_a_long_line(void) {
    enum { MANY = 1000000 };
    char (*names)[8] = malloc(MANY * sizeof *names);
    SplayTree line;
    open_phone(&line);
    for (int i = 0; names != NULL && i < MANY; i++) {
        snprintf(names[i], sizeof names[i], "%07d", i % MANY);
        insert(&line, names[i]);
    }
    contains(&line, "0000000");
    destroy(&line);
    free(names);
}

int main(void) {
    printf("Some contacts are called more than others\n");
    printf("  you call Ann every day and the plumber once a year\n");
    printf("  a tree that keeps all its sides even makes both of them equally hard to find\n");
    printf("  this one keeps no sides even: it puts whoever you just called at the top\n");

    printf("\nSeven contacts\n");
    static const char *const SEVEN[] = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus"};
    SplayTree phone;
    open_phone(&phone);
    for (int i = 0; i < 7; i++) {
        insert(&phone, SEVEN[i]);
    }
    printf("  a new contact goes on top, so from Ann to Gus they make one long line\n");
    show("as (left, name, right): ", &phone);

    printf("\nCalling Ann\n");
    printf("  Ann is at the bottom, so the search looks at %d contacts\n", looks(&phone, "Ann"));
    contains(&phone, "Ann");
    show("then turns bring Ann to the top: ", &phone);
    printf("  calling Ann again looks at %d\n", looks(&phone, "Ann"));
    printf("  Ben was just above Ann, sixth from the top, and now needs %d: the whole path became shorter\n", looks(&phone, "Ben"));

    printf("\nCalling two others\n");
    contains(&phone, "Dan");
    show("Dan: ", &phone);
    contains(&phone, "Ann");
    show("Ann: ", &phone);
    printf("  those called lately are near the top, and the rest sink slowly\n");

    printf("\nSomeone who is not there\n");
    int found = contains(&phone, "Bob");
    printf("  contains Bob: %s, and the last contact looked at, %s, comes to the top\n", found ? "yes" : "no", (const char *) phone.root->key);
    insert(&phone, "Bob");
    show("that is a neighbour of Bob, so Bob can go right above: ", &phone);

    printf("\nA contact deleted\n");
    delete_key(&phone, "Bob");
    show("Bob comes to the top and is taken off, and the two sides are joined: ", &phone);
    destroy(&phone);

    printf("\nAny key with an order\n");
    static const Contact CONTACTS[] = {{"Gus", "555 0103"}, {"Ann", "555 0101"}, {"Dan", "555 0102"}};
    SplayTree contacts;
    create(&contacts, compare_contacts);
    for (int i = 0; i < 3; i++) {
        insert(&contacts, &CONTACTS[i]);
    }
    const char *comma = "";
    printf("  a tree of structs, ordered by name: ");
    in_order(&contacts, print_contact, &comma);
    printf("\n  at the top, the last one added: %s\n", ((const Contact *) contacts.root->key)->name);
    destroy(&contacts);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static char names[N][5];                    /* made-up names, c000 to c999, which are in order */
    static int order[N];
    static long looked[N];
    mixed_order(order, N);
    SplayTree tree;
    open_phone(&tree);
    for (int i = 0; i < N; i++) {
        snprintf(names[i], sizeof names[i], "c%03d", i % N);
        insert(&tree, names[i]);
    }
    printf("  1,000 contacts typed in from A to Z make a line: calling the first looks at %d\n", looks(&tree, names[0]));
    contains(&tree, names[0]);
    printf("  calling the same one again looks at %d\n", looks(&tree, names[0]));
    for (int i = 0; i < N; i++) {
        looked[i] = looks(&tree, names[order[i]]);
        contains(&tree, names[order[i]]);
    }
    print_costs("calling everyone once, in a mixed order", looked, N, "contacts looked at");
    for (int i = 0; i < N; i++) {               /* nine calls in ten go to one of five favourites */
        const char *name = names[order[i] % 10 == 0 ? order[i] : order[i] % 5 * 200];
        looked[i] = looks(&tree, name);
        contains(&tree, name);
    }
    print_costs("1,000 calls, nine in ten to the same five", looked, N, "contacts looked at");
    destroy(&tree);
    printf("  contains, insert and delete: best O(1), average O(log n) over many calls, worst O(n) for a single one\n");
    printf("  call stack: one call for two rows, so about %d calls deep for that line of 1,000\n", N / 2);
    printf("  a line of 1,000,000: %s\n", run_in_child(call_the_end_of_a_long_line));
    printf("  space: O(n), two pointers for each contact and nothing to keep the tree in shape\n");
    printf("  the price: even a search changes the tree, so two threads cannot search at the same time\n");
    printf("  already in C: nothing in the standard library\n");
    return 0;
}
