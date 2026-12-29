/** The edits of a rope, written recursively. */
#include "rope.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

using Node = Rope::Node;

/** Hangs two nodes below this joint, and adds up what is there. */
void Node::hang(Node *new_left, Node *new_right) {
    left = new_left;
    right = new_right;
    length = left->length + right->length;
    pieces = left->pieces + right->pieces;
}

/** Cuts a piece in two: this one keeps the first letters, and the rest is returned. */
Node *Node::cut(int letters) {
    Node *rest = new Node;
    rest->source = source;
    rest->start = start + letters;
    rest->length = length - letters;
    length = letters;
    return rest;
}

/** Whether one side has more than about two thirds of the pieces. */
bool Node::leans() const {
    return left != nullptr && 3 * std::max(left->pieces, right->pieces) > 2 * pieces + 3;
}

static Node *new_piece(const std::string &text) {
    Node *piece = new Node;
    piece->source = std::make_shared<const std::string>(text);
    piece->length = static_cast<int>(text.size());
    return piece;
}

static Node *new_joint(Node *left, Node *right) {
    Node *joint = new Node;
    joint->hang(left, right);
    return joint;
}

static void discard(Node *node) {
    if (node != nullptr) {
        discard(node->left);
        discard(node->right);
        delete node;
    }
}

Rope::~Rope() {
    discard(top_node);
}

static char letter_at(const Node *node, int place) {
    if (node->left == nullptr) {
        return (*node->source)[static_cast<size_t>(node->start + place)];
    }
    return place < node->left->length ? letter_at(node->left, place) : letter_at(node->right, place - node->left->length);
}

/** Writes down all pieces from left to right, and the joint behind each of them. Returns how many pieces there are so far. */
static size_t gather(Node *node, std::vector<Node *> &pieces, std::vector<Node *> &joints, size_t n) {
    if (node->left == nullptr) {
        pieces[n] = node;
        return n + 1;
    }
    n = gather(node->left, pieces, joints, n);
    joints[n - 1] = node;
    return gather(node->right, pieces, joints, n);
}

static Node *hang_in_halves(const std::vector<Node *> &pieces, const std::vector<Node *> &joints, size_t from, size_t to) {
    if (to - from == 1) {
        return pieces[from];
    }
    size_t middle = (from + to) / 2;
    Node *joint = joints[middle - 1];
    joint->hang(hang_in_halves(pieces, joints, from, middle), hang_in_halves(pieces, joints, middle, to));
    return joint;
}

/** Hangs the pieces below a joint anew when it leans to one side. */
static Node *settled(Node *node) {
    if (!node->leans()) {
        return node;
    }
    size_t n = static_cast<size_t>(node->pieces);
    std::vector<Node *> pieces(n), joints(n);
    gather(node, pieces, joints, 0);
    return hang_in_halves(pieces, joints, 0, n);
}

/** Returns what stands in the place of the node now. */
static Node *put_in(Node *node, int place, Node *piece) {
    if (node == nullptr) {
        return piece;
    }
    if (node->left == nullptr) {
        if (place == 0) {
            return new_joint(piece, node);
        }
        if (place == node->length) {
            return new_joint(node, piece);
        }
        Node *rest = node->cut(place);
        return new_joint(new_joint(node, piece), rest);
    }
    if (place < node->left->length) {
        node->hang(put_in(node->left, place, piece), node->right);
    } else {
        node->hang(node->left, put_in(node->right, place - node->left->length, piece));
    }
    return settled(node);
}

/** The places are counted from the first letter of the node. Returns what is left of the node, or nullptr. */
static Node *take_out(Node *node, int from, int to) {
    if (node == nullptr || from >= node->length || to <= 0 || from == to) {
        return node;
    }
    if (from <= 0 && to >= node->length) {
        discard(node);
        return nullptr;
    }
    if (node->left == nullptr) {
        Node *rest = to < node->length ? node->cut(to) : nullptr;
        if (from <= 0) {
            delete node;
            return rest;
        }
        node->length = from;
        return rest == nullptr ? node : new_joint(node, rest);
    }
    int before = node->left->length;
    Node *left = take_out(node->left, from, to), *right = take_out(node->right, from - before, to - before);
    if (left == nullptr || right == nullptr) {
        delete node;
        return left == nullptr ? right : left;
    }
    node->hang(left, right);
    return settled(node);
}

static void write(const Node *node, std::string &out) {
    if (node == nullptr) {
        return;
    }
    if (node->left == nullptr) {
        out += node->text();
    } else {
        write(node->left, out);
        write(node->right, out);
    }
}

/** One letter of the text. O(log p) for p pieces. */
char Rope::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    return letter_at(top_node, place);
}

/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. */
void Rope::insert(int place, const std::string &text) {
    if (place < 0 || place > length()) {
        throw std::out_of_range("no such place in the text");
    }
    if (text.empty()) {
        return;
    }
    top_node = put_in(top_node, place, new_piece(text));
}

/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
void Rope::erase(int from, int to) {
    if (from < 0 || to < from || to > length()) {
        throw std::out_of_range("no such places in the text");
    }
    top_node = take_out(top_node, from, to);
}

/** The whole text. O(n) for the letters, and the way through all the pieces. */
std::string Rope::text() const {
    std::string out;
    write(top_node, out);
    return out;
}
