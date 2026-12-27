/**
 * A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.
 *
 * Two rules hold at all times. A red node never has a red node directly below it. And every way down from the
 * root to an empty place passes the same number of black nodes. The shortest way possible is all black, and
 * the longest has a red node after every black one, so no way is more than twice as long as another, and the
 * tree never has more than 2 x log2(n + 1) rows.
 *
 * Insertion adds a red node, which can only break the first rule. Removing a black node breaks the second.
 * Both are put right on the way back up, by changing colours and by turning a part.
 * Written recursively, each call puts its own node right after the call below it returns.
 */
#ifndef RED_BLACK_TREE_HPP
#define RED_BLACK_TREE_HPP

#include <string>

class RedBlackTree {
public:
    struct Node {
        std::string key;
        Node *left = nullptr;
        Node *right = nullptr;
        bool red = true;            /* a new node is red */
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const std::string &key, void *context);

    RedBlackTree() = default;

    ~RedBlackTree() {
        destroy(top);
    }

    RedBlackTree(const RedBlackTree &) = delete;
    RedBlackTree &operator=(const RedBlackTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Is the key in the tree? Best O(1), average and worst O(log n). */
    bool contains(const std::string &key) const {
        return contains(top, key);
    }

    /** Insertion: a red node where the search ends, then the path is put right. False if the key was there. O(log n). */
    bool insert(const std::string &key) {
        bool added = insert(top, key);
        top->red = false;                       /* one more black node on every way down, so the rules hold */
        return added;
    }

    /**
     * Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then the path
     * is put right if a black node was lost. False if the key was not there. O(log n).
     */
    bool remove(const std::string &key) {
        int before = count;
        remove(top, key);
        if (top != nullptr) {
            top->red = false;
        }
        return count < before;
    }

    /** Every key in order, by an in-order walk. O(n). */
    void in_order(Visit visit, void *context) const {
        in_order(top, visit, context);
    }

private:
    static bool is_red(const Node *node) {
        return node != nullptr && node->red;
    }

    static bool has_red_below(const Node *node) {
        return is_red(node->left) || is_red(node->right);
    }

    /** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
    static void turn(Node *&place, bool to_the_left) {
        Node *down = place;
        if (to_the_left) {
            place = down->right;
            down->right = place->left;
            place->left = down;
        } else {
            place = down->left;
            down->left = place->right;
            place->right = down;
        }
    }

    /** Puts a black node right when there are two reds in a row below it. O(1). */
    static void separate_reds(Node *&place) {
        Node *node = place;
        bool on_left = is_red(node->left) && has_red_below(node->left);
        bool on_right = is_red(node->right) && has_red_below(node->right);
        if (node->red || (!on_left && !on_right)) {
            return;
        }
        if (is_red(node->left) && is_red(node->right)) {
            node->left->red = false;            /* the black moves down one row, to both sides */
            node->right->red = false;
            node->red = true;
            return;
        }
        if (on_left && is_red(node->left->right)) {
            turn(node->left, true);             /* the second red is on the inside: turn it outside first */
        } else if (on_right && is_red(node->right->left)) {
            turn(node->right, false);
        }
        turn(place, on_right);
        place->red = false;
        node->red = true;
    }

    /** Deletes a node that has at most one side, and puts that side in its place. True if a black node was lost. */
    bool take_out(Node *&place) {
        Node *gone = place;
        place = gone->left != nullptr ? gone->left : gone->right;
        bool black_missing = !gone->red && place == nullptr;
        if (place != nullptr) {
            place->red = false;                 /* a single node on one side is always red: it becomes the lost black */
        }
        delete gone;
        count--;
        return black_missing;
    }

    /**
     * One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1).
     * True if the whole part now has a black too few.
     */
    static bool restore_black(Node *&place, bool on_left) {
        Node *node = place;
        Node *&other = on_left ? node->right : node->left;
        if (other->red) {                       /* turn the red one up, so that the other side is black */
            other->red = false;
            node->red = true;
            turn(place, on_left);
            return restore_black(on_left ? place->left : place->right, on_left);
        }
        if (!has_red_below(other)) {            /* take a black from the other side too */
            other->red = true;
            bool black_missing = !node->red;    /* a red top can turn black to make up for it */
            node->red = false;
            return black_missing;
        }
        if (!is_red(on_left ? other->right : other->left)) {
            turn(other, !on_left);              /* the red one is on the inside: turn it outside first */
        }
        turn(place, on_left);
        place->red = node->red;
        place->left->red = false;
        place->right->red = false;
        return false;
    }

    /** Recursive in every version: the tree is never high enough for that to matter. */
    static void destroy(Node *node) {
        if (node != nullptr) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

    static bool contains(const Node *node, const std::string &key) {
        if (node == nullptr) {                  /* base case: an empty part holds nothing */
            return false;
        }
        if (key < node->key) {
            return contains(node->left, key);
        }
        return !(node->key < key) || contains(node->right, key);
    }

    bool insert(Node *&place, const std::string &key) {
        if (place == nullptr) {
            place = new Node{key};
            count++;
            return true;
        }
        bool added = key < place->key ? insert(place->left, key) : place->key < key && insert(place->right, key);
        separate_reds(place);
        return added;
    }

    /** Removes below a place. True if the part now has a black too few. */
    bool remove(Node *&place, const std::string &key) {
        if (place == nullptr) {
            return false;
        }
        if (key < place->key) {
            return remove(place->left, key) && restore_black(place, true);
        }
        if (place->key < key) {
            return remove(place->right, key) && restore_black(place, false);
        }
        if (place->left == nullptr || place->right == nullptr) {
            return take_out(place);
        }
        return remove_smallest(place->right, place->key) && restore_black(place, false);
    }

    /** Takes the smallest key out of a part that is not empty, and stores it in key. */
    bool remove_smallest(Node *&place, std::string &key) {
        if (place->left == nullptr) {
            key = place->key;
            return take_out(place);
        }
        return remove_smallest(place->left, key) && restore_black(place, true);
    }

    static void in_order(const Node *node, Visit visit, void *context) {
        if (node != nullptr) {
            in_order(node->left, visit, context);
            visit(node->key, context);
            in_order(node->right, visit, context);
        }
    }

    Node *top = nullptr;
    int count = 0;
};

#endif
