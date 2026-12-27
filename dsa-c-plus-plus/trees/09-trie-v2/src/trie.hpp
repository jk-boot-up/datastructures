/**
 * A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval",
 * and is usually spoken like "try".
 *
 * Words with the same beginning share the nodes of that beginning. So everything that starts with a few
 * letters is in one place, and finding a word takes one step for each of its letters, however many other words
 * there are. The price is memory: every node has room for all 26 letters.
 *
 * Written recursively: a word is its first letter, and then the rest of the word in the node below. The calls
 * go as deep as the word is long, so they cannot overflow the call stack.
 */
#ifndef TRIE_HPP
#define TRIE_HPP

#include <string>

class Trie {
public:
    /** Words are made of the letters a to z. */
    static constexpr int LETTERS = 26;

    /** One way down for each letter, and whether a word ends here. */
    struct Node {
        Node *below[LETTERS] = {};
        bool word = false;

        Node() = default;

        ~Node() {
            for (Node *node : below) {
                delete node;
            }
        }

        Node(const Node &) = delete;
        Node &operator=(const Node &) = delete;
    };

    const Node *root() const {
        return &top;
    }

    /** The number of words. */
    int size() const {
        return count;
    }

    /** Adds a word. False if it was there already. Throws std::invalid_argument for other characters than a to z. */
    bool insert(const std::string &word);

    /** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
    bool contains(const std::string &word) const;

    /** The words that start with some letters, in order, separated by commas, but no more than most. */
    std::string suggest(const std::string &start, int most) const;

    /** Takes a word out, and the nodes that no other word needs. False if it was not there. */
    bool remove(const std::string &word);

private:
    Node top;
    int count = 0;
};

#endif
