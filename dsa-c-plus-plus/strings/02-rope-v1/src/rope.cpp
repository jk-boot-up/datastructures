/** The edits of a rope, written with loops. */
#include "rope.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

using Node = Rope::Node;

/** Hangs two nodes below this joint, and adds up what is there. */
void Node::hang(Node *new_left, Node *new_right) {
    left = new_left;
    right = new_right;
    left->above = right->above = this;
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

Rope::~Rope() {
    Node *node = top_node;
    while (node != nullptr) {
        Node *next = node->left;
        if (next == nullptr) {
            next = node->right;
            delete node;
        } else {                    /* turn the left one up, until nothing is on the left */
            node->left = next->right;
            next->right = node;
        }
        node = next;
    }
}

/** The piece with the letter at a place; the end of the text belongs to the last piece. */
Node *Rope::find(int place) const {
    Node *node = top_node;
    while (node->left != nullptr) {
        if (place < node->left->length) {
            node = node->left;
        } else {
            place -= node->left->length;
            node = node->right;
        }
    }
    return node;
}

/** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
static int letters_before(const Node *piece) {
    int letters = 0;
    for (const Node *node = piece; node->above != nullptr; node = node->above) {
        if (node == node->above->right) {
            letters += node->above->left->length;
        }
    }
    return letters;
}

void Rope::replace(Node *above, Node *old, Node *node) {
    node->above = above;
    if (above == nullptr) {
        top_node = node;
    } else if (above->left == old) {
        above->left = node;
    } else {
        above->right = node;
    }
}

/** Takes a whole piece out. The joint above it is not needed any more, and its other side takes its place. */
void Rope::remove(Node *piece) {
    Node *joint = piece->above;
    if (joint == nullptr) {
        top_node = nullptr;
    } else {
        Node *above = joint->above;
        replace(above, joint, joint->left == piece ? joint->right : joint->left);
        delete joint;
        settle(above);
    }
    delete piece;
}

static void hang_anew(Node *node) {
    size_t n = static_cast<size_t>(node->pieces);
    std::vector<Node *> pieces, joints, waiting = {node};
    while (!waiting.empty()) {                      /* write down all pieces from left to right */
        Node *next = waiting.back();
        waiting.pop_back();
        if (next->left == nullptr) {
            pieces.push_back(next);
        } else {
            joints.push_back(next);
            waiting.push_back(next->right);
            waiting.push_back(next->left);
        }
    }
    std::vector<size_t> first(n);                   /* each joint gets a row of pieces, and shares it out in halves */
    size_t used = 1;
    for (size_t i = 0; i < used; i++) {
        int half = joints[i]->pieces / 2, rest = joints[i]->pieces - half;
        size_t middle = first[i] + static_cast<size_t>(half);
        joints[i]->left = half == 1 ? pieces[first[i]] : joints[used];
        if (half > 1) {
            first[used] = first[i];
            joints[used++]->pieces = half;
        }
        joints[i]->right = rest == 1 ? pieces[middle] : joints[used];
        if (rest > 1) {
            first[used] = middle;
            joints[used++]->pieces = rest;
        }
    }
    for (size_t i = used; i-- > 0; ) {              /* from the bottom to the top */
        joints[i]->hang(joints[i]->left, joints[i]->right);
    }
}

/** Adds up anew on the way to the top, and hangs the pieces anew below the highest joint that leans to one side. */
void Rope::settle(Node *node) {
    Node *leaning = nullptr;
    for (; node != nullptr; node = node->above) {
        node->hang(node->left, node->right);
        if (node->leans()) {
            leaning = node;
        }
    }
    if (leaning != nullptr) {
        hang_anew(leaning);
    }
}

/** One letter of the text. O(log p) for p pieces. */
char Rope::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    const Node *piece = find(place);
    return (*piece->source)[static_cast<size_t>(piece->start + place - letters_before(piece))];
}

/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. */
void Rope::insert(int place, const std::string &text) {
    if (place < 0 || place > length()) {
        throw std::out_of_range("no such place in the text");
    }
    if (text.empty()) {
        return;
    }
    Node *piece = new_piece(text);
    if (top_node == nullptr) {
        top_node = piece;
        return;
    }
    Node *old = find(place), *above = old->above, *joint;
    int inside = place - letters_before(old);
    if (inside == 0) {
        joint = new_joint(piece, old);
    } else if (inside == old->length) {
        joint = new_joint(old, piece);
    } else {
        Node *rest = old->cut(inside);
        joint = new_joint(new_joint(old, piece), rest);
    }
    replace(above, old, joint);
    settle(above);
}

/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
void Rope::erase(int from, int to) {
    if (from < 0 || to < from || to > length()) {
        throw std::out_of_range("no such places in the text");
    }
    while (from < to) {                             /* one piece after another */
        Node *piece = find(from), *above = piece->above;
        int inside = from - letters_before(piece);
        int gone = std::min(to - from, piece->length - inside);
        if (gone == piece->length) {
            remove(piece);
        } else if (inside > 0 && inside + gone < piece->length) {
            Node *rest = piece->cut(inside + gone); /* from the middle: a piece on each side is left */
            piece->length = inside;
            replace(above, piece, new_joint(piece, rest));
            settle(above);
        } else {
            piece->start += inside == 0 ? gone : 0; /* from an end: the window gets smaller */
            piece->length -= gone;
            settle(above);
        }
        to -= gone;
    }
}

/** The whole text. O(n) for the letters, and the way through all the pieces. */
std::string Rope::text() const {
    std::string out;
    while (static_cast<int>(out.size()) < length()) {
        out += find(static_cast<int>(out.size()))->text();
    }
    return out;
}
