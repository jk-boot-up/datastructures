/** The ternary search tree's operations, written recursively. */
#include "ternary_search_tree.hpp"

#include <stdexcept>

using Node = TernarySearchTree::Node;
static constexpr char ANY = TernarySearchTree::ANY;

/** Recursive in every version: it goes no deeper than the longest search. */
static void destroy(Node *node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->middle);
        destroy(node->right);
        delete node;
    }
}

TernarySearchTree::~TernarySearchTree() {
    destroy(top);
}

/** Makes one search tree of two, where every letter of the first is smaller than every letter of the second. */
static Node *joined(Node *smaller, Node *larger) {
    if (smaller == nullptr || larger == nullptr) {
        return smaller == nullptr ? larger : smaller;
    }
    Node *smallest = larger;
    while (smallest->left != nullptr) {
        smallest = smallest->left;
    }
    smallest->left = smaller;
    return larger;
}

/** Adds a word to a list that is separated by commas. */
static void list(const std::string &word, std::string &out) {
    out += (out.empty() ? "" : ", ") + word;
}

/** Adds the letters of a word from place i on. True if the word is new. */
static bool insert_rest(Node *&place, const std::string &word, size_t i) {
    if (place == nullptr) {
        place = new Node{word[i]};
    }
    if (word[i] < place->letter) {
        return insert_rest(place->left, word, i);
    }
    if (word[i] > place->letter) {
        return insert_rest(place->right, word, i);
    }
    if (i + 1 < word.size()) {
        return insert_rest(place->middle, word, i + 1);
    }
    bool added = !place->word;                  /* base case: the last letter has its node */
    place->word = true;
    return added;
}

/** The node of the last letter of a text that is not empty, or nullptr. */
static const Node *last(const Node *node, const std::string &text, size_t i = 0) {
    if (node == nullptr) {
        return nullptr;
    }
    if (text[i] != node->letter) {
        return last(text[i] < node->letter ? node->left : node->right, text, i);
    }
    return i + 1 == text.size() ? node : last(node->middle, text, i + 1);
}

static void remove_rest(Node *&place, const std::string &word, size_t i) {
    if (word[i] < place->letter) {
        remove_rest(place->left, word, i);
    } else if (word[i] > place->letter) {
        remove_rest(place->right, word, i);
    } else if (i + 1 < word.size()) {
        remove_rest(place->middle, word, i + 1);
    } else {
        place->word = false;
    }
    if (!place->word && place->middle == nullptr) {     /* no word needs this letter any more */
        Node *gone = place;
        place = joined(gone->left, gone->right);
        delete gone;
    }
}

/** Lists the words from a node on that fit the pattern; without a pattern, all of them. */
static void walk(const Node *node, std::string &text, const std::string *pattern, std::string &out) {
    if (node == nullptr) {
        return;
    }
    size_t i = text.size();
    char wanted = pattern == nullptr ? ANY : (*pattern)[i];
    bool is_last = pattern != nullptr && i + 1 == pattern->size();
    if (wanted == ANY || wanted < node->letter) {
        walk(node->left, text, pattern, out);
    }
    if (wanted == ANY || wanted == node->letter) {
        text.push_back(node->letter);
        if (node->word && (pattern == nullptr || is_last)) {
            list(text, out);
        }
        if (!is_last) {
            walk(node->middle, text, pattern, out);
        }
        text.pop_back();
    }
    if (wanted == ANY || wanted > node->letter) {
        walk(node->right, text, pattern, out);
    }
}

bool TernarySearchTree::insert(const std::string &word) {
    if (word.empty() || word.find(ANY) != std::string::npos) {
        throw std::invalid_argument("a word needs at least one letter, and no ?");
    }
    bool added = insert_rest(top, word, 0);
    count += added;
    return added;
}

bool TernarySearchTree::contains(const std::string &word) const {
    const Node *node = word.empty() ? nullptr : last(top, word);
    return node != nullptr && node->word;
}

std::string TernarySearchTree::starting_with(const std::string &start) const {
    std::string text = start, out;
    if (start.empty()) {
        walk(top, text, nullptr, out);
        return out;
    }
    const Node *node = last(top, start);
    if (node != nullptr) {
        if (node->word) {
            list(start, out);
        }
        walk(node->middle, text, nullptr, out);
    }
    return out;
}

std::string TernarySearchTree::matching(const std::string &pattern) const {
    std::string text, out;
    if (!pattern.empty()) {
        walk(top, text, &pattern, out);
    }
    return out;
}

bool TernarySearchTree::remove(const std::string &word) {
    if (!contains(word)) {
        return false;
    }
    remove_rest(top, word, 0);
    count--;
    return true;
}
