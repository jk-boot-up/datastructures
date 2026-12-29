/** Follows a writer who changes a sentence, and then a whole novel. */
#include <stdio.h>

#include "costs.h"
#include "mixed.h"
#include "rope.h"

/** Prints the pieces of the text with a bar between them. */
static void print_pieces(const struct node *node) {
    if (node->left == NULL) {
        printf("%.*s", node->length, node->letters);
    } else {
        print_pieces(node->left);
        printf("|");
        print_pieces(node->right);
    }
}

static void show(const Rope *text) {
    printf("  ");
    print_pieces(text->top);
    printf("\n");
}

static int height(const struct node *node) {
    if (node->left == NULL) {
        return 0;
    }
    int left = height(node->left), right = height(node->right);
    return 1 + (left > right ? left : right);
}

/** The steps from the top down to the piece with a letter. */
static int steps_to(const Rope *text, int place) {
    int steps = 0;
    for (const struct node *node = text->top; node->left != NULL; steps++) {
        if (place < node->left->length) {
            node = node->left;
        } else {
            place -= node->left->length;
            node = node->right;
        }
    }
    return steps;
}

int main(void) {
    enum { N = 1000 };
    static int order[N];
    static long costs[N];
    static char rain[100 * N + 1];
    Rope text, novel;
    create(&text);
    create(&novel);
    printf("A word is missing in a novel\n");
    printf("  in one long row of letters, a new word on the first page pushes all letters of the novel on\n");
    printf("  in a novel of 100,000 letters, that is 100,000 moves for one word\n");

    printf("\nA text in pieces\n");
    if (insert_text(&text, 0, "The fox ran home at night.") != STATUS_OK) {
        return 1;
    }
    show(&text);
    if (insert_text(&text, 4, "old ") != STATUS_OK) {
        return 1;
    }
    printf("  the fox is old, so cut the text at place 4, and put the new word between the two pieces:\n");
    show(&text);
    printf("  no letter has moved; a tree joins the %d pieces, and each joint knows how many letters are below it\n", text.top->pieces);

    printf("\nFinding a letter\n");
    printf("  what is at place 8? below the top there are %d letters on the left, places 0 to 7\n", text.top->left->length);
    printf("  so go to the right, and there it is the first one: %c, after %d step\n", letter_at(&text, 8), steps_to(&text, 8));
    printf("  and place 5 is on the left, then on the right: %c, after %d steps\n", letter_at(&text, 5), steps_to(&text, 5));

    printf("\nDeleting a word\n");
    if (delete_text(&text, 16, 21) != STATUS_OK) {
        return 1;
    }
    printf("  the word home goes, from place 16 up to 21\n");
    show(&text);
    printf("  its piece is cut in two, and the word is just left out\n");
    printf("  each piece is a window on a text that was typed once, and that is still there as it was:\n");
    printf("  %s\n", text.typed->next->letters);

    printf("\nNever leaning to one side\n");
    static const char *const MORE[] = {" He", " slept", " until", " the", " sun", " came", " up", " again."};
    for (int i = 0; i < 8; i++) {
        if (insert_text(&text, length(&text), MORE[i]) != STATUS_OK) {
            return 1;
        }
    }
    char whole[100];
    copy_text(&text, whole);
    printf("  eight more words, each put in at the end\n");
    printf("  %s\n", whole);
    printf("  when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves\n");
    printf("  %d pieces, and at most %d steps to each of them\n", text.top->pieces, height(text.top));
    destroy(&text);

    printf("\nGood days and bad days\n");
    for (int i = 0; i < 100 * N; i++) {
        rain[i] = "It rains. "[i % 10];
    }
    if (insert_text(&novel, 0, rain) != STATUS_OK) {
        return 1;
    }
    printf("  a novel of 100,000 letters in one piece: a letter is found after %d steps\n", steps_to(&novel, 50 * N));
    mixed_order(order, N);
    for (int i = 0; i < N; i++) {
        if (insert_text(&novel, 100 * order[i] + 5, "a new word ") != STATUS_OK) {
            return 1;
        }
    }
    printf("  1,000 times, a few words are put in, somewhere: now there are %d letters in %d pieces\n", length(&novel), novel.top->pieces);
    long deepest = 0;
    for (int i = 0; i < N; i++) {
        costs[i] = steps_to(&novel, 111 * i);
        deepest = costs[i] + 1 > deepest ? costs[i] + 1 : deepest;
    }
    print_costs("letters all over the novel are found after", costs, N, "steps");
    printf("  call stack: one call for each step and one for the piece, %ld deep at most, so it cannot overflow\n", deepest);
    destroy(&novel);
    printf("  letter_at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)\n");
    printf("  insert_text: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew\n");
    printf("  delete_text: the same for each piece that is touched\n");
    printf("  space: O(n + p), the letters that were typed, and two nodes for each piece\n");
    printf("  already in C: nothing\n");
    return 0;
}
