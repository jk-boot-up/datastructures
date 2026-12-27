/**
 * A binary tree: every node has at most two nodes below it, a left one and a right one.
 *
 * The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked;
 * a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and
 * post-order after them. Level order goes down the tree one row at a time.
 *
 * The walks are written with loops, so they must remember the way back themselves: the nodes they have
 * passed wait on a stack. It never holds more nodes than the tree is high.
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
        Waiting waiting;
        if (top != nullptr) {
            waiting.push(top);
        }
        while (!waiting.is_empty()) {
            const Node *node = waiting.pop();
            visit(node->data, context);
            if (node->right != nullptr) {
                waiting.push(node->right);      /* pushed first, so that it comes out after the left */
            }
            if (node->left != nullptr) {
                waiting.push(node->left);
            }
        }
    }

    /** In-order: everything on the left, then the node, then everything on its right. O(n). */
    void in_order(Visit visit, void *context) const {
        Waiting waiting;
        const Node *node = top;
        while (node != nullptr || !waiting.is_empty()) {
            for (; node != nullptr; node = node->left) {
                waiting.push(node);             /* as far left as possible, remembering the way */
            }
            node = waiting.pop();
            visit(node->data, context);
            node = node->right;
        }
    }

    /** Post-order: everything on the left, everything on the right, and the node last. O(n). */
    void post_order(Visit visit, void *context) const {
        Waiting waiting;
        const Node *node = top, *last_visited = nullptr;
        while (node != nullptr || !waiting.is_empty()) {
            for (; node != nullptr; node = node->left) {
                waiting.push(node);
            }
            const Node *above = waiting.peek();
            if (above->right != nullptr && above->right != last_visited) {
                node = above->right;            /* its right side has not been done yet */
            } else {
                visit(above->data, context);
                last_visited = waiting.pop();
            }
        }
    }

    /** Level order: row by row from the root down, each from left to right. O(n). */
    void level_order(Visit visit, void *context) const {
        Row row(top);
        while (row.count > 0) {
            for (int i = 0; i < row.count; i++) {
                visit(row.nodes[i]->data, context);
            }
            row.go_down();
        }
    }

    /** The number of nodes. O(n). */
    int size() const {
        int n = 0;
        for (Row row(top); row.count > 0; row.go_down()) {
            n += row.count;
        }
        return n;
    }

    /** The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). */
    int height() const {
        int rows = 0;
        for (Row row(top); row.count > 0; row.go_down()) {
            rows++;
        }
        return rows;
    }

    /** Search: the node that holds an element, or nullptr. Nothing says which way to go, so O(n). */
    const Node *find(const std::string &data) const {
        Waiting waiting;
        const Node *node = top;
        while (node != nullptr && !(node->data == data)) {
            if (node->right != nullptr) {
                waiting.push(node->right);
            }
            node = node->left != nullptr ? node->left : waiting.is_empty() ? nullptr : waiting.pop();
        }
        return node;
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

    /** The nodes a walk has passed and must come back to, newest first: a stack made of linked cells. */
    class Waiting {
    public:
        Waiting() = default;

        ~Waiting() {
            while (!is_empty()) {
                pop();
            }
        }

        Waiting(const Waiting &) = delete;
        Waiting &operator=(const Waiting &) = delete;

        bool is_empty() const {
            return newest == nullptr;
        }

        void push(const Node *node) {
            newest = new Cell{node, newest};
        }

        const Node *peek() const {
            return newest->node;
        }

        const Node *pop() {
            Cell *gone = newest;
            const Node *node = gone->node;
            newest = gone->below;
            delete gone;
            return node;
        }

    private:
        struct Cell {
            const Node *node;
            Cell *below;
        };
        Cell *newest = nullptr;
    };

    /** The nodes of one row, from left to right. */
    struct Row {
        const Node **nodes;
        int count;

        explicit Row(const Node *root) : nodes(new const Node *[1]{root}), count(root == nullptr ? 0 : 1) {
        }

        ~Row() {
            delete[] nodes;
        }

        Row(const Row &) = delete;
        Row &operator=(const Row &) = delete;

        /** Becomes the row below: the left and right nodes of every node in this one. */
        void go_down() {
            const Node **next = new const Node *[2 * count];
            int n = 0;
            for (int i = 0; i < count; i++) {
                if (nodes[i]->left != nullptr) {
                    next[n++] = nodes[i]->left;
                }
                if (nodes[i]->right != nullptr) {
                    next[n++] = nodes[i]->right;
                }
            }
            delete[] nodes;
            nodes = next;
            count = n;
        }
    };

    Node *top = nullptr;
};

#endif
