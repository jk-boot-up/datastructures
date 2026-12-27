/** The trie's operations, written recursively. */
#include "trie.hpp"

#include <stdexcept>

using Node = Trie::Node;

static bool is_letter(char c) {
    return c >= 'a' && c <= 'z';
}

static void check(const std::string &word) {
    if (word.empty()) {
        throw std::invalid_argument("a word needs at least one letter");
    }
    for (char c : word) {
        if (!is_letter(c)) {
            throw std::invalid_argument("only the letters a to z, not: " + word);
        }
    }
}

/** The number of letters with which words go on from a node. */
static int ways(const Node *node) {
    int n = 0;
    for (const Node *below : node->below) {
        n += below != nullptr;
    }
    return n;
}

/** The node at the end of some letters, or nullptr. The letters before place i have been followed already. */
static const Node *follow(const Node *node, const std::string &text, size_t i) {
    if (node == nullptr || i == text.size()) {  /* base case: all letters are used up, or no word goes on */
        return node;
    }
    return is_letter(text[i]) ? follow(node->below[text[i] - 'a'], text, i + 1) : nullptr;
}

/** Adds the rest of a word below a node. True if it is new. */
static bool insert_rest(Node *node, const std::string &word, size_t i) {
    if (i == word.size()) {
        bool added = !node->word;
        node->word = true;
        return added;
    }
    Node *&below = node->below[word[i] - 'a'];
    if (below == nullptr) {
        below = new Node;
    }
    return insert_rest(below, word, i + 1);
}

bool Trie::insert(const std::string &word) {
    check(word);
    bool added = insert_rest(&top, word, 0);
    count += added;
    return added;
}

bool Trie::contains(const std::string &word) const {
    const Node *node = follow(&top, word, 0);
    return node != nullptr && node->word;
}

/** Adds the words from a node on to out. text holds the letters on the way to the node. */
static void suggest_from(const Node *node, std::string &text, int &most, std::string &out) {
    if (node->word && most > 0) {
        out += (out.empty() ? "" : ", ") + text;
        most--;
    }
    for (int i = 0; i < Trie::LETTERS && most > 0; i++) {
        if (node->below[i] != nullptr) {
            text.push_back(static_cast<char>('a' + i));
            suggest_from(node->below[i], text, most, out);
            text.pop_back();
        }
    }
}

std::string Trie::suggest(const std::string &start, int most) const {
    std::string text = start, out;
    const Node *node = follow(&top, start, 0);
    if (node != nullptr) {
        suggest_from(node, text, most, out);
    }
    return out;
}

/** Takes the rest of a word out below a node. True if no word needs the node any more. */
static bool remove_rest(Node *node, const std::string &word, size_t i) {
    if (i == word.size()) {
        node->word = false;
    } else {
        Node *&below = node->below[word[i] - 'a'];
        if (remove_rest(below, word, i + 1)) {
            delete below;
            below = nullptr;
        }
    }
    return !node->word && ways(node) == 0;
}

bool Trie::remove(const std::string &word) {
    if (!contains(word)) {
        return false;
    }
    remove_rest(&top, word, 0);
    count--;
    return true;
}
