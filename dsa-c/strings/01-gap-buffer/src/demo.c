/** Follows somebody who types a letter in a text editor, and then changes it. */
#include <stdio.h>
#include <stdlib.h>

#include "costs.h"
#include "gap_buffer.h"
#include "mixed.h"

/** The array as it is in memory, with a dot for each free place. */
static void show(const GapBuffer *page, const char *after) {
    printf("  [");
    for (int i = 0; i < page->capacity; i++) {
        putchar(i >= page->gap_start && i < page->gap_end ? '.' : page->letters[i]);
    }
    printf("]%s\n", after);
}

/** Each letter that the cursor passes is moved once. */
static int moves_to(GapBuffer *page, int place) {
    int before = page->gap_start;
    move_to(page, place);
    return abs(place - before);
}

/** Typing a letter moves nothing, but when the gap is full, all letters are copied. */
static int moves_to_type(GapBuffer *page, char letter) {
    int copied = length(page) == page->capacity ? length(page) : 0;
    type_letter(page, letter);
    return copied;
}

int main(void) {
    GapBuffer page, book;
    if (create(&page, 12) != STATUS_OK || create(&book, 16384) != STATUS_OK) {
        return 1;
    }
    printf("Typing in the middle of a text\n");
    printf("  a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on\n");
    printf("  in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed\n");

    printf("\nA gap at the cursor\n");
    type_text(&page, "Dear An,");
    printf("  the trick: keep the free places where the cursor is, shown as dots here\n");
    show(&page, "  8 letters, 4 free places");

    printf("\nThe cursor moves\n");
    printf("  an n is missing, so the cursor goes one place back, and the comma jumps over the gap: %d move\n", moves_to(&page, 7));
    show(&page, "");
    printf("  the n goes into the gap: %d moves\n", moves_to_type(&page, 'n'));
    show(&page, "");

    printf("\nDeleting makes the gap larger\n");
    printf("  the cursor goes behind the first word: %d moves\n", moves_to(&page, 4));
    show(&page, "");
    for (int i = 0; i < 4; i++) {
        delete_before(&page);
    }
    printf("  the word is deleted, and the gap just begins earlier: 0 moves\n");
    show(&page, "");
    type_text(&page, "Hello");
    printf("  another word is typed\n");
    show(&page, "");

    printf("\nThe gap is full\n");
    int moves = 0;
    for (const char *letter = " dear"; *letter != '\0'; letter++) {
        moves += moves_to_type(&page, *letter);
    }
    printf("  five more letters, but only 2 free places: the array is doubled, and %d letters are copied once\n", moves);
    show(&page, "");
    char text[25];
    copy_text(&page, text);
    printf("  the text is: %s\n", text);
    destroy(&page);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static int order[N];
    static long costs[N];
    for (int i = 0; i < 10 * N; i++) {
        type_letter(&book, (char) ('a' + i % 26));
    }
    printf("  a text of 10,000 letters: a jump to the middle takes %d,000 moves, once\n", moves_to(&book, 5 * N) / 1000);
    for (int i = 0; i < N; i++) {
        costs[i] = moves_to_type(&book, 'x');
    }
    print_costs("1,000 letters typed there, one after another", costs, N, "moves");
    mixed_order(order, N);
    for (int i = 0; i < N; i++) {
        costs[i] = moves_to(&book, 11 * order[i]) + moves_to_type(&book, 'x');
    }
    print_costs("1,000 letters, each typed at quite another place", costs, N, "moves");
    destroy(&book);
    printf("  type_letter: O(1) on average, O(n) when the gap is full; delete_before, delete_after and letter_at: O(1)\n");
    printf("  move_to: best O(1), average and worst O(n), but a cursor mostly stays close to where it was\n");
    printf("  space: O(n), the text and the gap, and never more than twice the longest text so far\n");
    printf("  already in C: nothing\n");
    return 0;
}
