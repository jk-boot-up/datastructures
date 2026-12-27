/** Every behaviour the binary tree must have, including its edge cases. */
#include <string.h>

#include "binary_tree.h"
#include "check.h"

typedef Status (*WalkFn)(const struct node *root, VisitFn visit, void *context);

static const char *LETTERS[] = {"a", "b", "c", "d", "e", "f", "g"};

static int equal_strings(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static void append(const void *data, void *text) {
    strcat(text, data);
}

static const char *walk(const struct node *tree, WalkFn order) {
    static char text[32];
    text[0] = '\0';
    CHECK_INT(order(tree, append, text), STATUS_OK);
    return text;
}

/** Builds the tree a full array describes: the nodes below place i are at 2i + 1 and 2i + 2. A dot is a gap. */
static struct node *build(const char *places) {
    struct node *nodes[32] = {0};
    for (int i = (int) strlen(places) - 1; i >= 0; i--) {
        if (places[i] != '.') {
            nodes[i] = new_node(LETTERS[places[i] - 'a'], nodes[2 * i + 1], nodes[2 * i + 2]);
        }
    }
    return nodes[0];
}

static void an_empty_tree_has_nothing_to_walk(void) {
    CHECK_STR(walk(NULL, pre_order), "");
    CHECK_STR(walk(NULL, in_order), "");
    CHECK_STR(walk(NULL, post_order), "");
    CHECK_STR(walk(NULL, level_order), "");
    CHECK_INT(size(NULL), 0);
    CHECK_INT(height(NULL), 0);
    CHECK(find(NULL, "a", equal_strings) == NULL);
}

static void the_four_walks_of_a_full_tree(void) {
    struct node *tree = build("abcdefg");
    CHECK_STR(walk(tree, pre_order), "abdecfg");
    CHECK_STR(walk(tree, in_order), "dbeafcg");
    CHECK_STR(walk(tree, post_order), "debfgca");
    CHECK_STR(walk(tree, level_order), "abcdefg");
    destroy(tree);
}

static void the_walks_of_a_tree_with_gaps(void) {
    struct node *tree = build("abc.de...fg");
    CHECK_STR(walk(tree, pre_order), "abdfgce");
    CHECK_STR(walk(tree, in_order), "bfdgaec");
    CHECK_STR(walk(tree, post_order), "fgdbeca");
    CHECK_STR(walk(tree, level_order), "abcdefg");
    CHECK_INT(size(tree), 7);
    CHECK_INT(height(tree), 4);
    destroy(tree);
}

static void a_chain_is_walked_to_the_end(void) {
    struct node *tree = NULL;
    for (int i = 0; i < 500; i++) {
        tree = i % 2 == 0 ? new_node("", tree, NULL) : new_node("", NULL, tree);
    }
    CHECK_INT(size(tree), 500);
    CHECK_INT(height(tree), 500);
    CHECK_STR(walk(tree, post_order), "");
    CHECK_STR(walk(tree, in_order), "");
    destroy(tree);
}

static void an_element_is_found_wherever_it_is(void) {
    struct node *tree = build("abcdefg");
    for (int i = 0; i < 7; i++) {
        const struct node *node = find(tree, LETTERS[i], equal_strings);
        CHECK(node != NULL && strcmp(node->data, LETTERS[i]) == 0);
    }
    CHECK(find(tree, "z", equal_strings) == NULL);
    CHECK(find(tree, "c", equal_strings) == tree->right);
    destroy(tree);
}

void run_tests(void) {
    RUN(an_empty_tree_has_nothing_to_walk);
    RUN(the_four_walks_of_a_full_tree);
    RUN(the_walks_of_a_tree_with_gaps);
    RUN(a_chain_is_walked_to_the_end);
    RUN(an_element_is_found_wherever_it_is);
}
