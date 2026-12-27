/** Follows a guessing game, higher or lower, and the tree that its questions make. */
#include <stdio.h>

#include "binary_search_tree.h"
#include "costs.h"
#include "mixed.h"

/** A guess and the player who made it: a type of our own, ordered by the number. */
typedef struct {
    int number;
    const char *player;
} Guess;

static int compare_int(const void *a, const void *b) {
    int x = *(const int *) a, y = *(const int *) b;
    return (x > y) - (x < y);
}

static int compare_guess(const void *a, const void *b) {
    return compare_int(&((const Guess *) a)->number, &((const Guess *) b)->number);
}

/* The tree keeps addresses, so the demo's numbers live here: the address of NUMBER[n] stands for n. */
static int NUMBER[1000];
#define KEY(n) (&NUMBER[n])

static int number_of(const void *key) {
    return *(const int *) key;
}

static void print_guess(const void *key, void *comma) {
    const char **before = comma;
    const Guess *g = key;
    printf("%s%d by %s", *before, g->number, g->player);
    *before = ", ";
}

static void open_game(BinarySearchTree *tree) {
    create(tree, compare_int);
}

/** Writes each part of the tree in brackets: (left key right). */
static void shape(const struct node *node) {
    if (node == NULL) {
        printf("-");
    } else if (node->left == NULL && node->right == NULL) {
        printf("%d", number_of(node->key));
    } else {
        printf("(");
        shape(node->left);
        printf(" %d ", number_of(node->key));
        shape(node->right);
        printf(")");
    }
}

static void show(const char *label, const BinarySearchTree *tree) {
    printf("  %s", label);
    shape(tree->root);
    printf("\n");
}

static void print(const void *key, void *comma) {
    const char **before = comma;
    printf("%s%d", *before, number_of(key));
    *before = ", ";
}

/** The questions a search asks: the nodes on the way to the number, or to the empty place where it would be. */
static int questions(const BinarySearchTree *tree, int number) {
    int n = 0;
    const struct node *node = tree->root;
    while (node != NULL) {
        n++;
        if (number_of(node->key) == number) {
            break;
        }
        node = number < number_of(node->key) ? node->left : node->right;
    }
    return n;
}

static long costs(const char *what, const BinarySearchTree *tree, int n) {
    static long asked[1000];
    long worst = 0;
    for (int i = 0; i < n; i++) {
        asked[i] = questions(tree, i);
        worst = asked[i] > worst ? asked[i] : worst;
    }
    print_costs(what, asked, n, "questions");
    return worst;
}

int main(void) {
    enum { N = 1000 };
    for (int i = 0; i < N; i++) {
        NUMBER[i] = i;
    }
    printf("Higher or lower?\n");
    printf("  a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes\n");
    printf("  every answer throws away half of what is left, so 7 questions are always enough\n");
    printf("  a sorted array can be searched like that, but a new number has to push the others along\n");

    printf("\nQuestions in a tree\n");
    static const int FIRST[] = {50, 25, 75, 12, 37, 62, 87};
    BinarySearchTree tree;
    open_game(&tree);
    for (int i = 0; i < 7; i++) {
        insert(&tree, KEY(FIRST[i]));
    }
    printf("  50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right\n");
    show("as (left, key, right): ", &tree);

    printf("\nPlaying the game\n");
    printf("  contains 37: %s, lower than 50, higher than 25, found: %d questions\n", contains(&tree, KEY(37)) ? "yes" : "no", questions(&tree, 37));
    printf("  contains 40: %s, higher than 37, and nothing is there: %d questions\n", contains(&tree, KEY(40)) ? "yes" : "no", questions(&tree, 40));
    insert(&tree, KEY(40));
    show("that empty place is exactly where 40 belongs, so insert puts it there: ", &tree);

    printf("\nAll in order\n");
    const char *comma = "";
    printf("  left side, key, right side: ");
    in_order(&tree, print, &comma);
    const void *smallest;
    const void *largest;
    min_key(&tree, &smallest);
    max_key(&tree, &largest);
    printf("\n  the smallest is %d, as far left as possible; the largest is %d, as far right\n", number_of(smallest), number_of(largest));

    printf("\nNumbers taken out\n");
    delete_key(&tree, KEY(12));
    show("12 has nothing below it, so it just goes: ", &tree);
    delete_key(&tree, KEY(37));
    show("37 has one side, and that side takes its place: ", &tree);
    delete_key(&tree, KEY(50));
    show("50 has two sides, so the next larger number, 62, takes its place: ", &tree);
    destroy(&tree);

    printf("\nAny key with an order\n");
    static const Guess GUESSES[] = {{41, "Ann"}, {73, "Ben"}, {18, "Cat"}};
    BinarySearchTree guesses;
    create(&guesses, compare_guess);
    for (int i = 0; i < 3; i++) {
        insert(&guesses, &GUESSES[i]);
    }
    comma = "";
    printf("  a tree of structs, ordered by the number: ");
    in_order(&guesses, print_guess, &comma);
    printf("\n  the tree only calls the comparison function it is given, so that function decides the order\n");
    destroy(&guesses);

    printf("\nGood days and bad days\n");
    static int order[N];
    mixed_order(order, N);
    BinarySearchTree mixed, sorted;
    open_game(&mixed);
    open_game(&sorted);
    for (int i = 0; i < N; i++) {
        insert(&mixed, KEY(order[i]));
        insert(&sorted, KEY(i));
    }
    long deepest = costs("1,000 numbers that arrived in a mixed order", &mixed, N);
    costs("1,000 numbers that arrived sorted", &sorted, N);
    printf("  sorted, every number is higher than the last, so the tree is one long line to the right\n");
    printf("  contains, insert and delete: O(height), which is O(log n) on average and O(n) at worst\n");
    printf("  call stack: one call for each question, up to %ld in the mixed tree and 1000 in the sorted one\n", deepest);
    printf("  space: O(n), two pointers for each key\n");
    printf("  already in C: nothing in the standard library; POSIX has tsearch\n");
    destroy(&mixed);
    destroy(&sorted);
    return 0;
}
