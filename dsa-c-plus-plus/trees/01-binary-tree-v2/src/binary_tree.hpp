/**
 * A binary tree: every node has at most two nodes below it, a left one and a right one.
 *
 * The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked;
 * a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and
 * post-order after them. Level order goes down the tree one row at a time.
 *
 * Each part below a node is a smaller tree, so every walk is written recursively. The call stack remembers
 * the way back, which takes as many frames as the tree is high.
 */
#ifndef BINARY_TREE_HPP
#define BINARY_TREE_HPP

#include <string>

class BinaryTree {
public:
    struct Node {
        std::string data;
        Node *left = nullptr;
        Node *right = nullptr;
    };

    /** Called with each element of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const std::string &data, void *context);

    BinaryTree() = default;

    ~BinaryTree() {
        destroy(top);
    }

    BinaryTree(const BinaryTree &) = delete;
    BinaryTree &operator=(const BinaryTree &) = delete;

    Node *root() const {
        return top;
    }

    /** Starts the tree again with one node. */
    Node *set_root(const std::string &data) {
        return replace(top, data);
    }

    /** Hangs a new node on the left of a node, in place of what was there. */
    Node *set_left(Node *node, const std::string &data) {
        return replace(node->left, data);
    }

    /** Hangs a new node on the right of a node, in place of what was there. */
    Node *set_right(Node *node, const std::string &data) {
        return replace(node->right, data);
    }

    /** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
    void pre_order(Visit visit, void *context) const {
        pre_order(top, visit, context);
    }

    /** In-order: everything on the left, then the node, then everything on its right. O(n). */
    void in_order(Visit visit, void *context) const {
        in_order(top, visit, context);
    }

    /** Post-order: everything on the left, everything on the right, and the node last. O(n). */
    void post_order(Visit visit, void *context) const {
        post_order(top, visit, context);
    }

    /** Level order: row by row from the root down, each from left to right. O(n) for a full tree, O(n x height) at worst. */
    void level_order(Visit visit, void *context) const {
        int rows = height();
        for (int row = 0; row < rows; row++) {
            visit_row(top, row, visit, context);
        }
    }

    /** The number of nodes. O(n). */
    int size() const {
        return size(top);
    }

    /** The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). */
    int height() const {
        return height(top);
    }

    /** Search: the node that holds an element, or nullptr. Nothing says which way to go, so O(n). */
    const Node *find(const std::string &data) const {
        return find(top, data);
    }

private:
    static Node *replace(Node *&place, const std::string &data) {
        destroy(place);
        place = new Node{data};
        return place;
    }

    /**
     * Deletes a node and all below it. A loop in every version, since a tree too deep for recursion must still be
     * deleted: while there is a left node, it is turned up to the top, until the top has only a right one.
     */
    static void destroy(Node *node) {
        while (node != nullptr) {
            if (node->left != nullptr) {
                Node *left = node->left;
                node->left = left->right;
                left->right = node;
                node = left;
            } else {
                Node *right = node->right;
                delete node;
                node = right;
            }
        }
    }

    static void pre_order(const Node *node, Visit visit, void *context) {
        if (node == nullptr) {                  /* base case: an empty part needs no work */
            return;
        }
        visit(node->data, context);
        pre_order(node->left, visit, context);
        pre_order(node->right, visit, context);
    }

    static void in_order(const Node *node, Visit visit, void *context) {
        if (node == nullptr) {
            return;
        }
        in_order(node->left, visit, context);
        visit(node->data, context);
        in_order(node->right, visit, context);
    }

    static void post_order(const Node *node, Visit visit, void *context) {
        if (node == nullptr) {
            return;
        }
        post_order(node->left, visit, context);
        post_order(node->right, visit, context);
        visit(node->data, context);
    }

    /** Visits the nodes that are down rows below a node. */
    static void visit_row(const Node *node, int down, Visit visit, void *context) {
        if (node == nullptr) {
            return;
        }
        if (down == 0) {
            visit(node->data, context);
            return;
        }
        visit_row(node->left, down - 1, visit, context);
        visit_row(node->right, down - 1, visit, context);
    }

    static int size(const Node *node) {
        return node == nullptr ? 0 : 1 + size(node->left) + size(node->right);
    }

    static int height(const Node *node) {
        if (node == nullptr) {
            return 0;
        }
        int left = height(node->left), right = height(node->right);
        return 1 + (left > right ? left : right);
    }

    static const Node *find(const Node *node, const std::string &data) {
        if (node == nullptr || node->data == data) {
            return node;
        }
        const Node *found = find(node->left, data);
        return found != nullptr ? found : find(node->right, data);
    }

    Node *top = nullptr;
};

#endif
