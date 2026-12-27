/** Follows someone who draws a family tree: a person, two parents above, and their parents above them. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "binary_tree.h"
#include "child.h"

/** A person in the family: a type of our own, to show that the tree holds any type. */
typedef struct {
    const char *name;
    int born;
} Person;

static const Person IDA = {"Ida", 2001}, RUTH = {"Ruth", 1972}, OMAR = {"Omar", 1970}, NELL = {"Nell", 1945},
    KARL = {"Karl", 1941}, VERA = {"Vera", 1938}, ZOE = {"Zoe", 1990};
#define PERSON(p) (&(p))

static int equal_people(const void *a, const void *b) {
    const Person *x = a, *y = b;
    return x->born == y->born && strcmp(x->name, y->name) == 0;
}

/** Prints an element of a walk, with a comma before every one but the first. */
static void print(const void *data, void *comma) {
    const Person *p = data;
    const char **before = comma;
    printf("%s%s %d", *before, p->name, p->born);
    *before = ", ";
}

static void print_char(const void *data, void *comma) {
    const char **before = comma;
    printf("%s%c", *before, *(const char *) data);
    *before = ", ";
}

typedef Status (*WalkFn)(const struct node *root, VisitFn visit, void *context);

static void show(const char *label, const struct node *tree, WalkFn walk, VisitFn how) {
    const char *comma = "";
    printf("  %s", label);
    walk(tree, how, &comma);
    printf("\n");
}

static void count(const void *data, void *visits) {
    (void) data;
    ++*(int *) visits;
}

static int visits(const struct node *tree) {
    int n = 0;
    in_order(tree, count, &n);
    return n;
}

/** The nodes find looks at until it meets the one sought, or all of them: they come in pre-order. */
static int looked_at(const struct node *node, const struct node *sought, int *met) {
    if (node == NULL || *met) {
        return 0;
    }
    *met = node == sought;
    int n = 1 + looked_at(node->left, sought, met);
    return n + looked_at(node->right, sought, met);
}

/** A tree of n nodes: a chain to the left, or one that fills every row. Built from the last node to the first. */
static struct node *build(int n, int chain) {
    struct node **nodes = calloc(2 * (size_t) n + 2, sizeof *nodes);
    for (int i = n - 1; i >= 0; i--) {
        nodes[i] = chain ? new_node(PERSON(IDA), nodes[i + 1], NULL) : new_node(PERSON(IDA), nodes[2 * i + 1], nodes[2 * i + 2]);
    }
    struct node *root = nodes[0];
    free(nodes);
    return root;
}

static void walk_a_long_chain(void) {
    struct node *deep = build(1000000, 1);
    visits(deep);
    destroy(deep);
}

int main(void) {
    printf("Everyone has two parents\n");
    struct node *ruth = new_node(PERSON(RUTH), new_node(PERSON(NELL), NULL, NULL), new_node(PERSON(KARL), NULL, NULL));
    struct node *omar = new_node(PERSON(OMAR), NULL, new_node(PERSON(VERA), NULL, NULL));
    struct node *tree = new_node(PERSON(IDA), ruth, omar);
    printf("  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's\n");
    printf("  a list cannot show this: after Ruth, who comes next, Omar or Nell?\n");
    printf("  in a tree each person has a place on the left and a place on the right for the two above them\n");
    printf("  it holds %d people in %d generations, and the root is Ida\n", size(tree), height(tree));

    printf("\nReading it generation by generation\n");
    show("level order: ", tree, level_order, print);

    printf("\nFollowing one side to the end\n");
    show("pre-order, a person before the parents: ", tree, pre_order, print);
    show("in-order, a person between the parents: ", tree, in_order, print);
    show("post-order, a person after both parents: ", tree, post_order, print);
    printf("  the three take the same path; they differ only in when they write the name down\n");

    printf("\nThe way back\n");
    printf("  in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made\n");
    printf("  %d calls deep: the %d generations, and one call that finds nobody\n", height(tree) + 1, height(tree));

    printf("\nIs Karl in the family?\n");
    int met = 0;
    printf("  find Karl: visits %d people\n", looked_at(tree, find(tree, PERSON(KARL), equal_people), &met));
    met = 0;
    printf("  find Zoe: %s, after all %d, because nothing says which side to try\n",
           find(tree, PERSON(ZOE), equal_people) == NULL ? "nobody" : "found", looked_at(tree, NULL, &met));
    destroy(tree);

    printf("\nOne tree, any type\n");
    static const char SUM[] = "23+4x";
    struct node *plus = new_node(&SUM[2], new_node(&SUM[0], NULL, NULL), new_node(&SUM[1], NULL, NULL));
    struct node *times = new_node(&SUM[4], plus, new_node(&SUM[3], NULL, NULL));
    show("characters this time, for the sum (2 + 3) x 4, in post-order: ", times, post_order, print_char);
    printf("  a calculator works in that order: both numbers first, and then what to do with them\n");
    destroy(times);

    printf("\nGood days and bad days\n");
    struct node *full = build(1023, 0), *chain = build(1023, 1);
    printf("  1,023 people with every row full: %d visits, height %d\n", visits(full), height(full));
    printf("  1,023 people, each with one known parent: %d visits, height %d\n", visits(chain), height(chain));
    printf("  every walk visits every node once: O(n) time in the best, average and worst case\n");
    printf("  space for the way back: O(height), from about log2(n) in a full tree to n in a chain\n");
    destroy(full);
    destroy(chain);
    printf("  a chain of 1,000,000: %s\n", run_in_child(walk_a_long_chain));
    printf("  a full tree of that size is only 21 calls deep\n");
    printf("  already in C: nothing\n");
    return 0;
}
