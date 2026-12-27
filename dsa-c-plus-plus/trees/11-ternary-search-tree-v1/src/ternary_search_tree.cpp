/** The ternary search tree's operations, written with loops. */
#include "ternary_search_tree.hpp"

#include <stdexcept>
#include <vector>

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

/** The way on from a node for a letter: left, right, or the middle when the letter fits. */
static Node **way_on(Node *node, char letter) {
    return letter < node->letter ? &node->left : letter > node->letter ? &node->right : &node->middle;
}

/** Adds the letters of a word from place i on. True if the word is new. */
static bool insert_rest(Node *&top, const std::string &word, size_t i) {
    Node **place = &top;
    while (true) {
        if (*place == nullptr) {
            *place = new Node{word[i]};
        }
        Node *node = *place;
        if (word[i] == node->letter && i + 1 == word.size()) {
            bool added = !node->word;
            node->word = true;
            return added;
        }
        place = way_on(node, word[i]);
        i += word[i] == node->letter;
    }
}

/** The node of the last letter of a text that is not empty, or nullptr. */
static const Node *last(const Node *node, const std::string &text) {
    size_t i = 0;
    while (node != nullptr) {
        if (text[i] != node->letter) {
            node = text[i] < node->letter ? node->left : node->right;
        } else if (++i == text.size()) {
            return node;
        } else {
            node = node->middle;
        }
    }
    return nullptr;
}

static void remove_rest(Node *&top, const std::string &word, size_t i) {
    Node **place = &top;
    Node **cut = &top;                          /* the highest place from which on every node serves this word alone */
    while (true) {
        Node *node = *place;
        if (node->left != nullptr || node->right != nullptr) {
            cut = place;
        }
        if (word[i] == node->letter && i + 1 == word.size()) {
            node->word = false;
            if (node->middle != nullptr) {
                return;                         /* longer words need every node */
            }
            break;
        }
        place = way_on(node, word[i]);
        if (word[i] != node->letter || node->word) {
            cut = place;
        }
        i += word[i] == node->letter;
    }
    Node *gone = *cut;
    *cut = joined(gone->left, gone->right);
    while (gone != nullptr) {                   /* from there on, only the middle ways are left */
        Node *next = gone->middle;
        delete gone;
        gone = next;
    }
}

/** Lists the words from a node on that fit the pattern; without a pattern, all of them. */
static void walk(const Node *start, std::string &text, const std::string *pattern, std::string &out) {
    struct Task {
        const Node *node;
        size_t length;                          /* the letters of the text before this node */
        bool left_is_done;
    };
    std::vector<Task> waiting;
    if (start != nullptr) {
        waiting.push_back({start, text.size(), false});
    }
    while (!waiting.empty()) {
        auto [node, i, left_is_done] = waiting.back();
        waiting.pop_back();
        char wanted = pattern == nullptr ? ANY : (*pattern)[i];
        if (!left_is_done) {                    /* the right side goes in first, so that it comes out last */
            if (node->right != nullptr && (wanted == ANY || wanted > node->letter)) {
                waiting.push_back({node->right, i, false});
            }
            if (wanted == ANY || wanted == node->letter) {
                waiting.push_back({node, i, true});
            }
            if (node->left != nullptr && (wanted == ANY || wanted < node->letter)) {
                waiting.push_back({node->left, i, false});
            }
            continue;
        }
        text.resize(i);
        text.push_back(node->letter);
        bool is_last = pattern != nullptr && i + 1 == pattern->size();
        if (node->word && (pattern == nullptr || is_last)) {
            list(text, out);
        }
        if (node->middle != nullptr && !is_last) {
            waiting.push_back({node->middle, i + 1, false});
        }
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
