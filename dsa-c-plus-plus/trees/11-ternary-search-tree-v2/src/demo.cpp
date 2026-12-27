/** Follows a spell-checker: is it a word, and if not, what could it have been? */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "mixed.hpp"
#include "ternary_search_tree.hpp"

using Node = TernarySearchTree::Node;

/** Writes a node as (left letter>middle right), with a star when a word ends there. */
static std::string shape(const Node *node) {
    if (node == nullptr) {
        return "-";
    }
    std::string text(1, node->letter);
    text += node->word ? "*" : "";
    text += node->middle == nullptr ? "" : ">" + shape(node->middle);
    return node->left == nullptr && node->right == nullptr ? text
         : "(" + shape(node->left) + " " + text + " " + shape(node->right) + ")";
}

static int nodes(const Node *node) {
    return node == nullptr ? 0 : 1 + nodes(node->left) + nodes(node->middle) + nodes(node->right);
}

/** The letters a search compares: one in each node on its way. */
static int compared(const TernarySearchTree &tree, const std::string &word) {
    int n = 0;
    size_t i = 0;
    for (const Node *node = tree.root(); node != nullptr && i < word.size(); n++) {
        if (word[i] == node->letter) {
            node = node->middle;
            i++;
        } else {
            node = word[i] < node->letter ? node->left : node->right;
        }
    }
    return n;
}

/** One of 1,000 made-up words that end in "ing", from aaaing to jjjing. */
static std::string made_up(int i) {
    std::string word = "aaaing";
    word[0] = static_cast<char>('a' + i / 100);
    word[1] = static_cast<char>('a' + i / 10 % 10);
    word[2] = static_cast<char>('a' + i % 10);
    return word;
}

static void costs(const char *what, const TernarySearchTree &tree, int n) {
    static long letters[1000];
    for (int i = 0; i < n; i++) {
        letters[i] = compared(tree, made_up(i));
    }
    print_costs(what, letters, n, "letters compared");
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "A word list that must be small\n";
    std::cout << "  a spell-checker needs a list of all words, and a trie finds any of them in a few steps\n";
    std::cout << "  but each node of a trie has 26 places for the next letter, and nearly all are empty\n";

    std::cout << "\nOne letter, three ways on\n";
    TernarySearchTree words;
    words.insert("then");
    std::cout << "  here a node has one letter; when it fits, go on in the middle: " << shape(words.root()) << '\n';
    words.insert("than");
    std::cout << "  than fits up to e, where it needs an a: smaller, so to the left of e\n";
    std::cout << "  as (left letter>middle right), with a star where a word ends: " << shape(words.root()) << '\n';
    words.insert("thin");
    words.insert("this");
    std::cout << "  thin needs an i, to the right of e, and this an s, to the right of its n: " << shape(words.root()) << '\n';
    words.insert("she");
    words.insert("we");
    std::cout << "  she and we: " << shape(words.root()) << '\n';

    std::cout << "\nIs it a word?\n";
    std::cout << "  contains(this) = " << words.contains("this") << " after comparing " << compared(words, "this") << " letters: t, h, e, i, n, s\n";
    std::cout << "  contains(thus) = " << words.contains("thus") << " after " << compared(words, "thus") << ": nothing is to the right of i\n";

    std::cout << "\nWhat could it have been?\n";
    std::cout << "  someone could not read a letter: th?n fits " << words.matching("th?n") << '\n';
    std::cout << "  thi? fits " << words.matching("thi?") << "; ??" << "? fits " << words.matching("??" "?") << '\n';
    std::cout << "  at a question mark the search goes all three ways, and otherwise only one\n";
    std::cout << "  words that start with th, in order: " << words.starting_with("th") << '\n';

    std::cout << "\nA word taken out\n";
    words.remove("then");
    std::cout << "  without then, a and i are joined, and " << nodes(words.root()) << " nodes are left: " << shape(words.root()) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int order[n];
    mixed_order(order, n);
    TernarySearchTree mixed, sorted;
    for (int i = 0; i < n; i++) {
        mixed.insert(made_up(order[i]));
        sorted.insert(made_up(i));
    }
    costs("1,000 words that arrived in a mixed order", mixed, n);
    costs("1,000 words that arrived from A to Z", sorted, n);
    std::cout << "  in order, each new letter goes to the right of the last, and the letters of one place make a line\n";
    std::cout << "  contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)\n";
    std::cout << "  best O(1), when the first letter is already missing\n";
    std::cout << "  call stack: one call for each letter compared, " << compared(sorted, made_up(n - 1)) << " deep for the last word from A to Z\n";
    std::cout << "  space: " << nodes(sorted.root()) << " nodes, as many as a trie, but of " << sizeof(Node) << " bytes each instead of 216\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
