/** Follows somebody who types a letter in a text editor, and then changes it. */
#include <cstdlib>
#include <iostream>
#include <string>

#include "costs.hpp"
#include "gap_buffer.hpp"
#include "mixed.hpp"

/** The array as it is in memory, with a dot for each free place. */
static void show(const GapBuffer &page, const char *after = "") {
    std::string text = page.text(), gap(page.capacity() - page.length(), '.');
    std::cout << "  [" << text.substr(0, page.cursor()) << gap << text.substr(page.cursor()) << ']' << after << '\n';
}

/** Each letter that the cursor passes is moved once. */
static int moves_to(GapBuffer &page, int place) {
    int before = page.cursor();
    page.move_to(place);
    return std::abs(place - before);
}

/** Typing a letter moves nothing, but when the gap is full, all letters are copied. */
static int moves_to_type(GapBuffer &page, char letter) {
    int copied = page.length() == page.capacity() ? page.length() : 0;
    page.type(letter);
    return copied;
}

int main() {
    std::cout << "Typing in the middle of a text\n";
    std::cout << "  a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on\n";
    std::cout << "  in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed\n";

    std::cout << "\nA gap at the cursor\n";
    GapBuffer page(12);
    page.type("Dear An,");
    std::cout << "  the trick: keep the free places where the cursor is, shown as dots here\n";
    show(page, "  8 letters, 4 free places");

    std::cout << "\nThe cursor moves\n";
    int moves = moves_to(page, 7);
    std::cout << "  an n is missing, so the cursor goes one place back, and the comma jumps over the gap: " << moves << " move\n";
    show(page);
    moves = moves_to_type(page, 'n');
    std::cout << "  the n goes into the gap: " << moves << " moves\n";
    show(page);

    std::cout << "\nDeleting makes the gap larger\n";
    moves = moves_to(page, 4);
    std::cout << "  the cursor goes behind the first word: " << moves << " moves\n";
    show(page);
    for (int i = 0; i < 4; i++) {
        page.delete_before();
    }
    std::cout << "  the word is deleted, and the gap just begins earlier: 0 moves\n";
    show(page);
    page.type("Hello");
    std::cout << "  another word is typed\n";
    show(page);

    std::cout << "\nThe gap is full\n";
    moves = 0;
    for (char letter : std::string(" dear")) {
        moves += moves_to_type(page, letter);
    }
    std::cout << "  five more letters, but only 2 free places: the array is doubled, and " << moves << " letters are copied once\n";
    show(page);
    std::cout << "  the text is: " << page.text() << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    static long costs[n];
    GapBuffer book(16384);
    for (int i = 0; i < 10 * n; i++) {
        book.type(static_cast<char>('a' + i % 26));
    }
    std::cout << "  a text of 10,000 letters: a jump to the middle takes " << moves_to(book, 5 * n) / 1000 << ",000 moves, once\n";
    for (long &cost : costs) {
        cost = moves_to_type(book, 'x');
    }
    print_costs("1,000 letters typed there, one after another", costs, n, "moves");
    mixed_order(order, n);
    for (int i = 0; i < n; i++) {
        costs[i] = moves_to(book, 11 * order[i]) + moves_to_type(book, 'x');
    }
    print_costs("1,000 letters, each typed at quite another place", costs, n, "moves");
    std::cout << "  type: O(1) on average, O(n) when the gap is full; delete_before, delete_after and at: O(1)\n";
    std::cout << "  move_to: best O(1), average and worst O(n), but a cursor mostly stays close to where it was\n";
    std::cout << "  space: O(n), the text and the gap, and never more than twice the longest text so far\n";
    std::cout << "  already in C++: nothing; std::string pushes all later letters on\n";
    return 0;
}
