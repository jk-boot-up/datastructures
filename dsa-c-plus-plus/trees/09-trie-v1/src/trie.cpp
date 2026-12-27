/** The trie's operations, written with loops. */
#include "trie.hpp"

#include <stdexcept>
#include <vector>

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

/** The node at the end of some letters, or nullptr. */
static const Node *follow(const Node *node, const std::string &text) {
    for (size_t i = 0; i < text.size() && node != nullptr; i++) {
        node = is_letter(text[i]) ? node->below[text[i] - 'a'] : nullptr;
    }
    return node;
}

bool Trie::insert(const std::string &word) {
    check(word);
    Node *node = &top;
    for (char c : word) {
        Node *&below = node->below[c - 'a'];
        if (below == nullptr) {
            below = new Node;
        }
        node = below;
    }
    if (node->word) {
        return false;
    }
    node->word = true;
    count++;
    return true;
}

bool Trie::contains(const std::string &word) const {
    const Node *node = follow(&top, word);
    return node != nullptr && node->word;
}

std::string Trie::suggest(const std::string &start, int most) const {
    const Node *node = follow(&top, start);
    std::string text = start, out;
    if (node == nullptr || most <= 0) {
        return out;
    }
    /* The way down is kept in path and in text. When a node has no more letters to offer, the walk goes back up
       by one, and carries on after the letter it came from. */
    std::vector<const Node *> path{node};
    int found = 0, letter = 0;
    if (node->word) {
        out = text;
        found++;
    }
    while (found < most) {
        while (letter < LETTERS && path.back()->below[letter] == nullptr) {
            letter++;
        }
        if (letter < LETTERS) {
            path.push_back(path.back()->below[letter]);
            text.push_back(static_cast<char>('a' + letter));
            if (path.back()->word) {
                out += (found++ > 0 ? ", " : "") + text;
            }
            letter = 0;
        } else if (path.size() == 1) {
            break;
        } else {
            letter = text.back() - 'a' + 1;
            text.pop_back();
            path.pop_back();
        }
    }
    return out;
}

bool Trie::remove(const std::string &word) {
    if (!contains(word)) {
        return false;
    }
    Node *node = &top;
    Node **cut = nullptr;                       /* below the lowest node on the way that another word needs */
    for (char c : word) {
        Node **below = &node->below[c - 'a'];
        if (cut == nullptr || node->word || ways(node) > 1) {
            cut = below;
        }
        node = *below;
    }
    node->word = false;
    if (ways(node) == 0) {
        delete *cut;                            /* and all below it */
        *cut = nullptr;
    }
    count--;
    return true;
}
