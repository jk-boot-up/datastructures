/**
 * A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.
 *
 * Comparing a key with one node says which side it must be on, so a search goes down one path and never
 * looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys arrive in a
 * mixed order, but n when they arrive sorted, because then every key goes to the same side.
 *
 * The key type needs only <. Two keys are equal when neither is smaller.
 */
#ifndef BINARY_SEARCH_TREE_HPP
#define BINARY_SEARCH_TREE_HPP

#include <stdexcept>

template <typename K>
class BinarySearchTree {
public:
    struct Node {
        K key;
        Node *left = nullptr;
        Node *right = nullptr;
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, void *context);

    BinarySearchTree() = default;

    /** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
    ~BinarySearchTree() {
        while (top != nullptr) {
            if (top->left != nullptr) {
                Node *left = top->left;
                top->left = left->right;
                left->right = top;
                top = left;
            } else {
                Node *right = top->right;
                delete top;
                top = right;
            }
        }
    }

    BinarySearchTree(const BinarySearchTree &) = delete;
    BinarySearchTree &operator=(const BinarySearchTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Is the key in the tree? Best O(1), average O(log n), worst O(n). */
    bool contains(const K &key) const {
        const Node *node = top;
        while (node != nullptr) {
            if (key < node->key) {
                node = node->left;
            } else if (node->key < key) {
                node = node->right;
            } else {
                return true;
            }
        }
        return false;
    }

    /** Insertion: the search shows the empty place where the key belongs. False if it was there. Average O(log n), worst O(n). */
    bool insert(const K &key) {
        Node **place = find(&top, key);
        if (*place != nullptr) {
            return false;
        }
        *place = new Node{key};
        count++;
        return true;
    }

    /**
     * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next
     * larger key, the smallest on its right, and that key's old node is removed instead. False if the key was
     * not there. Average O(log n), worst O(n).
     */
    bool remove(const K &key) {
        Node **place = find(&top, key);
        if (*place == nullptr) {
            return false;
        }
        if ((*place)->left != nullptr && (*place)->right != nullptr) {
            Node *node = *place;
            place = smallest(&node->right);
            node->key = (*place)->key;
        }
        Node *gone = *place;
        *place = gone->left != nullptr ? gone->left : gone->right;
        delete gone;
        count--;
        return true;
    }

    /** The smallest key: as far left as possible. O(height). */
    const K &min() const {
        const Node *node = checked_root();
        while (node->left != nullptr) {
            node = node->left;
        }
        return node->key;
    }

    /** The largest key: as far right as possible. O(height). */
    const K &max() const {
        const Node *node = checked_root();
        while (node->right != nullptr) {
            node = node->right;
        }
        return node->key;
    }

    /**
     * Every key in order, by an in-order walk. While a node has a left side, that side's largest node is made to
     * point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n).
     */
    void in_order(Visit visit, void *context) {
        Node *node = top;
        while (node != nullptr) {
            if (node->left != nullptr) {
                Node *back = node->left;
                while (back->right != nullptr && back->right != node) {
                    back = back->right;
                }
                if (back->right == nullptr) {
                    back->right = node;
                    node = node->left;
                    continue;
                }
                back->right = nullptr;
            }
            visit(node->key, context);
            node = node->right;
        }
    }

private:
    const Node *checked_root() const {
        if (top == nullptr) {
            throw std::logic_error("the tree is empty");
        }
        return top;
    }

    /** The address of the pointer to the key's node, or of the empty pointer where the key belongs. */
    static Node **find(Node **place, const K &key) {
        while (*place != nullptr) {
            if (key < (*place)->key) {
                place = &(*place)->left;
            } else if ((*place)->key < key) {
                place = &(*place)->right;
            } else {
                break;
            }
        }
        return place;
    }

    static Node **smallest(Node **place) {
        while ((*place)->left != nullptr) {
            place = &(*place)->left;
        }
        return place;
    }

    Node *top = nullptr;
    int count = 0;
};

#endif
