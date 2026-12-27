/** The radix tree's operations, written with loops. */
#include "radix_tree.hpp"

#include <stdexcept>
#include <vector>

using Node = RadixTree::Node;

/** Deletes everything below a node. Recursive in every version: it goes no deeper than the longest word. */
static void destroy_below(Node &node) {
    while (node.below != nullptr) {
        Node *gone = node.below;
        node.below = gone->next;
        destroy_below(*gone);
        delete gone;
    }
}

RadixTree::~RadixTree() {
    destroy_below(top);
}

/** The pointer to the node below whose piece begins with a letter, or the place where such a node belongs. */
static Node **place_for(Node &node, char letter) {
    Node **place = &node.below;
    while (*place != nullptr && (*place)->piece[0] < letter) {
        place = &(*place)->next;
    }
    return place;
}

static const Node *below_for(const Node &node, char letter) {
    const Node *below = node.below;
    while (below != nullptr && below->piece[0] < letter) {
        below = below->next;
    }
    return below != nullptr && below->piece[0] == letter ? below : nullptr;
}

/** Does text go on with this piece at place i? */
static bool has_at(const std::string &text, size_t i, const std::string &piece) {
    return text.compare(i, piece.size(), piece) == 0;
}

/** Cuts a node's piece in two: the letters from place at on move to a new node below. */
static void split(Node &node, size_t at) {
    node.below = new Node{node.piece.substr(at), node.word, node.below, nullptr};
    node.piece.resize(at);
    node.word = false;
}

/** The node one piece further along a word, which is made, or cut to fit, if need be. */
static Node &step(Node &node, const std::string &word, size_t i) {
    Node **place = place_for(node, word[i]);
    if (*place == nullptr || (*place)->piece[0] != word[i]) {
        *place = new Node{word.substr(i), false, nullptr, *place};      /* the rest is one new piece */
    }
    Node &below = **place;
    size_t shared = 1;
    while (shared < below.piece.size() && i + shared < word.size() && below.piece[shared] == word[i + shared]) {
        shared++;
    }
    if (shared < below.piece.size()) {
        split(below, shared);
    }
    return below;
}

/** Takes away a node that is not a word and has nothing below it, or joins it with a single node below it. */
static void tidy(Node **place) {
    Node *node = *place;
    if (node->word) {
        return;
    }
    if (node->below == nullptr) {
        *place = node->next;
        delete node;
    } else if (node->below->next == nullptr) {
        Node *gone = node->below;
        node->piece += gone->piece;
        node->word = gone->word;
        node->below = gone->below;
        delete gone;
    }
}

static bool insert_rest(Node &root, const std::string &word, size_t i) {
    Node *node = &root;
    while (i < word.size()) {
        node = &step(*node, word, i);
        i += node->piece.size();
    }
    bool added = !node->word;
    node->word = true;
    return added;
}

static bool contains_rest(const Node &root, const std::string &word, size_t i) {
    const Node *node = &root;
    while (i < word.size()) {
        node = below_for(*node, word[i]);
        if (node == nullptr || !has_at(word, i, node->piece)) {
            return false;
        }
        i += node->piece.size();
    }
    return node->word;
}

static void remove_rest(Node &root, const std::string &word, size_t i) {
    Node *node = &root;
    Node **place = nullptr, **above = nullptr;
    while (i < word.size()) {
        above = place;
        place = place_for(*node, word[i]);
        node = *place;
        i += node->piece.size();
    }
    node->word = false;
    tidy(place);
    if (above != nullptr) {
        tidy(above);                            /* it may have lost one of its two ways on */
    }
}

/** Adds the words from a node on to out. text holds the pieces on the way to the node. */
static void suggest_from(const Node &start, std::string &text, int &most, std::string &out) {
    std::vector<const Node *> path;             /* the nodes above, to come back to */
    const Node *node = &start;
    while (most > 0) {
        if (node->word) {
            out += (out.empty() ? "" : ", ") + text;
            most--;
        }
        if (node->below != nullptr) {
            path.push_back(node);
            node = node->below;
        } else {
            while (!path.empty() && node->next == nullptr) {        /* back up to where something is left to do */
                text.resize(text.size() - node->piece.size());
                node = path.back();
                path.pop_back();
            }
            if (path.empty()) {
                return;
            }
            text.resize(text.size() - node->piece.size());
            node = node->next;
        }
        text += node->piece;
    }
}

bool RadixTree::insert(const std::string &word) {
    if (word.empty()) {
        throw std::invalid_argument("a word needs at least one letter");
    }
    bool added = insert_rest(top, word, 0);
    count += added;
    return added;
}

bool RadixTree::contains(const std::string &word) const {
    return contains_rest(top, word, 0);
}

bool RadixTree::remove(const std::string &word) {
    if (word.empty() || !contains(word)) {
        return false;
    }
    remove_rest(top, word, 0);
    count--;
    return true;
}

std::string RadixTree::suggest(const std::string &start, int most) const {
    const Node *node = &top;
    std::string text, out;                      /* text: the pieces on the way to the node */
    while (text.size() < start.size()) {
        size_t i = text.size();
        node = below_for(*node, start[i]);
        if (node == nullptr || !has_at(node->piece, 0, start.substr(i, node->piece.size()))) {
            return out;                         /* neither is the beginning of the other */
        }
        text += node->piece;
    }
    suggest_from(*node, text, most, out);
    return out;
}
