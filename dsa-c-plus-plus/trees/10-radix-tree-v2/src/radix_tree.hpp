/**
 * A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way
 * to go on.
 *
 * In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two
 * only when a new word leaves its piece in the middle, and two nodes become one again when the word that made
 * them part is gone. So there are never twice as many nodes as words, however long the words are.
 *
 * Written recursively: a word is a piece, and then the rest of the word below it. There are at most as many
 * calls as the word has letters, so they cannot overflow the call stack.
 */
#ifndef RADIX_TREE_HPP
#define RADIX_TREE_HPP

#include <string>

class RadixTree {
public:
    /** A piece of a word, and the first of the nodes below it. Nodes side by side are in order. */
    struct Node {
        std::string piece;
        bool word = false;          /* true when the pieces on the way to here make a whole word */
        Node *below = nullptr;
        Node *next = nullptr;
    };

    RadixTree() = default;
    ~RadixTree();

    RadixTree(const RadixTree &) = delete;
    RadixTree &operator=(const RadixTree &) = delete;

    const Node *root() const {
        return &top;
    }

    /** The number of words. */
    int size() const {
        return count;
    }

    /** Adds a word. False if it was there already. O(length of the word). */
    bool insert(const std::string &word);

    /** Is this a whole word of the tree? O(length of the word). */
    bool contains(const std::string &word) const;

    /** The words that start with some letters, in order, separated by commas, but no more than most. */
    std::string suggest(const std::string &start, int most) const;

    /** Takes a word out, and joins the pieces that no longer branch. False if it was not there. */
    bool remove(const std::string &word);

private:
    Node top;
    int count = 0;
};

#endif
