/** Follows the phone keyboard again, when its words are long and share long beginnings. */
#include <iostream>
#include <string>

#include "radix_tree.hpp"

using Node = RadixTree::Node;

/** Writes the tree with a star after each word: (inter(net* view*)). */
static std::string shape(const Node *node) {
    std::string out = node->piece + (node->word ? "*" : "");
    for (const Node *below = node->below; below != nullptr; below = below->next) {
        out += (below == node->below ? "(" : " ") + shape(below);
    }
    return out + (node->below != nullptr ? ")" : "");
}

static int nodes(const Node *node) {
    int n = 1;
    for (const Node *below = node->below; below != nullptr; below = below->next) {
        n += nodes(below);
    }
    return n;
}

/** The nodes a trie would need for the same words: one for each letter, and the empty one at the top. */
static size_t trie_nodes(const Node *node) {
    size_t n = node->piece.empty() ? 1 : node->piece.size();
    for (const Node *below = node->below; below != nullptr; below = below->next) {
        n += trie_nodes(below);
    }
    return n;
}

/** The nodes below the top one that a word of the tree goes through. */
static int pieces(const RadixTree &tree, const std::string &word) {
    int n = 0;
    const Node *node = tree.root();
    for (size_t i = 0; i < word.size(); i += node->piece.size(), n++) {
        for (node = node->below; node->piece[0] != word[i]; node = node->next) {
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

int main() {
    std::cout << std::boolalpha;
    std::cout << "Lonely letters\n";
    std::cout << "  a trie keeps a phone's words as a tree with one letter in each node\n";
    std::cout << "  for interview it needs nine nodes in a row, though there is nowhere else to go on the way\n";

    std::cout << "\nA whole piece in one node\n";
    RadixTree words;
    words.insert("interview");
    std::cout << "  so keep the letters together until something branches off: " << shape(words.root()) << '\n';
    words.insert("internet");
    std::cout << "  internet leaves that piece after inter, so the piece is cut there: " << shape(words.root()) << '\n';
    words.insert("interval");
    std::cout << "  interval goes along one letter further, v: " << shape(words.root()) << '\n';
    words.insert("intern");
    std::cout << "  intern ends in the middle of net, so that is cut as well: " << shape(words.root()) << '\n';
    std::cout << "  " << words.size() << " words in " << nodes(words.root()) << " nodes, where a trie would need " << trie_nodes(words.root()) << '\n';

    std::cout << "\nIs it a word?\n";
    std::cout << "  contains(internet) = " << words.contains("internet") << ", through " << pieces(words, "internet") << " nodes: inter, n, et\n";
    std::cout << "  contains(inter) = " << words.contains("inter") << ": a piece, but not a word\n";
    std::cout << "  contains(interest) = " << words.contains("interest") << ": after inter, no piece starts with e\n";

    std::cout << "\nWhat the phone suggests\n";
    std::cout << "  i, n, t, e, r, v: " << words.suggest("interv", 10) << '\n';
    std::cout << "  i, n: " << words.suggest("in", 10) << '\n';
    std::cout << "  the letters typed may end in the middle of a piece; then the rest of the piece comes with them\n";

    std::cout << "\nA word taken out\n";
    words.remove("interval");
    std::cout << "  without interval nothing branches after v, so v and iew are one piece again: " << shape(words.root()) << '\n';
    words.remove("intern");
    std::cout << "  without intern, n and et are too: " << shape(words.root()) << '\n';

    std::cout << "\nGood days and bad days\n";
    RadixTree many;
    for (int i = 0; i < 1000; i++) {
        many.insert(made_up(i));
    }
    std::cout << "  among 1,000 words of six letters, finding one goes through " << pieces(many, made_up(500)) << " nodes instead of 6\n";
    std::cout << "  contains, insert and remove: O(length of the word), since all its letters are still compared\n";
    std::cout << "  best O(1), when no word starts with its first letter\n";
    std::cout << "  call stack: one call for each piece and one for the end of the word, " << pieces(many, made_up(500)) + 1 << " deep here\n";
    std::cout << "  space: " << nodes(many.root()) << " nodes, where a trie needs " << trie_nodes(many.root()) << '\n';
    std::cout << "  at worst it needs two nodes for each word, and never more, however long the words are\n";
    std::cout << "  already in C++: nothing; computers on the internet use such a tree to decide where to send data\n";
    return 0;
}
