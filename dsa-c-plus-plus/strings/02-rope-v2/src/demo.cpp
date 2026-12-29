/** Follows a writer who changes a sentence, and then a whole novel. */
#include <algorithm>
#include <iostream>
#include <string>

#include "costs.hpp"
#include "mixed.hpp"
#include "rope.hpp"

/** The pieces of the text with a bar between them. */
static std::string pieces(const Rope::Node *node) {
    return node->left == nullptr ? node->text() : pieces(node->left) + "|" + pieces(node->right);
}

static int height(const Rope::Node *node) {
    return node->left == nullptr ? 0 : 1 + std::max(height(node->left), height(node->right));
}

/** The steps from the top down to the piece with a letter. */
static int steps_to(const Rope &text, int place) {
    int steps = 0;
    for (const Rope::Node *node = text.top(); node->left != nullptr; steps++) {
        if (place < node->left->length) {
            node = node->left;
        } else {
            place -= node->left->length;
            node = node->right;
        }
    }
    return steps;
}

int main() {
    std::cout << "A word is missing in a novel\n";
    std::cout << "  in one long row of letters, a new word on the first page pushes all letters of the novel on\n";
    std::cout << "  in a novel of 100,000 letters, that is 100,000 moves for one word\n";

    std::cout << "\nA text in pieces\n";
    const std::string typed = "The fox ran home at night.";
    Rope text(typed);
    std::cout << "  " << pieces(text.top()) << '\n';
    text.insert(4, "old ");
    std::cout << "  the fox is old, so cut the text at place 4, and put the new word between the two pieces:\n";
    std::cout << "  " << pieces(text.top()) << '\n';
    std::cout << "  no letter has moved; a tree joins the " << text.pieces() << " pieces, and each joint knows how many letters are below it\n";

    std::cout << "\nFinding a letter\n";
    std::cout << "  what is at place 8? below the top there are " << text.top()->left->length << " letters on the left, places 0 to 7\n";
    std::cout << "  so go to the right, and there it is the first one: " << text.at(8) << ", after " << steps_to(text, 8) << " step\n";
    std::cout << "  and place 5 is on the left, then on the right: " << text.at(5) << ", after " << steps_to(text, 5) << " steps\n";

    std::cout << "\nDeleting a word\n";
    text.erase(16, 21);
    std::cout << "  the word home goes, from place 16 up to 21\n";
    std::cout << "  " << pieces(text.top()) << '\n';
    std::cout << "  its piece is cut in two, and the word is just left out\n";
    std::cout << "  each piece is a window on a text that was typed once, and that is still there as it was:\n";
    std::cout << "  " << *text.top()->right->left->source << '\n';

    std::cout << "\nNever leaning to one side\n";
    for (const char *word : {" He", " slept", " until", " the", " sun", " came", " up", " again."}) {
        text.insert(text.length(), word);
    }
    std::cout << "  eight more words, each put in at the end\n";
    std::cout << "  " << text.text() << '\n';
    std::cout << "  when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves\n";
    std::cout << "  " << text.pieces() << " pieces, and at most " << height(text.top()) << " steps to each of them\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    std::string rain;
    for (int i = 0; i < 100 * n / 10; i++) {
        rain += "It rains. ";
    }
    Rope novel(rain);
    std::cout << "  a novel of 100,000 letters in one piece: a letter is found after " << steps_to(novel, 50 * n) << " steps\n";
    static int order[n];
    static long costs[n];
    mixed_order(order, n);
    for (int place : order) {
        novel.insert(100 * place + 5, "a new word ");
    }
    std::cout << "  1,000 times, a few words are put in, somewhere: now there are " << novel.length() << " letters in " << novel.pieces()
              << " pieces\n";
    long deepest = 0;
    for (int i = 0; i < n; i++) {
        costs[i] = steps_to(novel, 111 * i);
        deepest = std::max(deepest, costs[i] + 1);
    }
    print_costs("letters all over the novel are found after", costs, n, "steps");
    std::cout << "  call stack: one call for each step and one for the piece, " << deepest << " deep at most, so it cannot overflow\n";
    std::cout << "  at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)\n";
    std::cout << "  insert: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew\n";
    std::cout << "  erase: the same for each piece that is touched\n";
    std::cout << "  space: O(n + p), the letters that were typed, and two nodes for each piece\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
