/**
 * A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.
 *
 * A trie node has room for all 26 letters, and most of that room is empty. Here a node has one letter and three
 * ways on: left for a smaller letter in the same place, right for a larger one, and the middle for the next
 * letter of the word. It works for any letters, and the words stay in order.
 *
 * The left and right ways make small search trees, so they have the weakness of search trees: words that arrive
 * in order make them long, and words in a mixed order keep them low.
 *
 * Written recursively. A call goes one node further, so there are at most as many as the letters of the word,
 * and the letters tried in each place.
 */
#ifndef TERNARY_SEARCH_TREE_HPP
#define TERNARY_SEARCH_TREE_HPP

#include <string>

class TernarySearchTree {
public:
    /** In a pattern, this stands for any letter. */
    static constexpr char ANY = '?';

    struct Node {
        char letter;
        bool word = false;          /* true when a word ends with this letter */
        Node *left = nullptr;       /* for a smaller letter in the same place of the word */
        Node *middle = nullptr;     /* for the next letter of the word, once this one fits */
        Node *right = nullptr;      /* for a larger letter in the same place of the word */
    };

    TernarySearchTree() = default;
    ~TernarySearchTree();

    TernarySearchTree(const TernarySearchTree &) = delete;
    TernarySearchTree &operator=(const TernarySearchTree &) = delete;

    const Node *root() const {
        return top;
    }

    /** The number of words. */
    int size() const {
        return count;
    }

    /** Adds a word. False if it was there. Average O(length + log n). */
    bool insert(const std::string &word);

    /** Is this a whole word of the tree? Average O(length + log n). */
    bool contains(const std::string &word) const;

    /** The words that start with some letters, in order, separated by commas. */
    std::string starting_with(const std::string &start) const;

    /** The words that fit a pattern in which ANY stands for any one letter, in order, separated by commas. */
    std::string matching(const std::string &pattern) const;

    /** Takes a word out, and the nodes that no other word needs. False if it was not there. */
    bool remove(const std::string &word);

private:
    Node *top = nullptr;
    int count = 0;
};

#endif
