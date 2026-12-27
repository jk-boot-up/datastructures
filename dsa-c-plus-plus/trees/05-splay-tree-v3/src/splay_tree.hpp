/**
 * A splay tree: a binary search tree that brings every key it is asked for to the top.
 *
 * Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up by turning
 * the nodes on its path two at a time, which also brings everything else on that path to about half its depth.
 * One search can still take n steps, but m searches together never take more than about m x log2(n), because a
 * long path is cut in half by using it.
 *
 * Written with one loop on the way down: the tree is taken apart into the keys that are smaller and the keys
 * that are larger, and put together again below the key sought.
 *
 * The key type needs only <. Two keys are equal when neither is smaller.
 */
#ifndef SPLAY_TREE_HPP
#define SPLAY_TREE_HPP

template <typename K>
class SplayTree {
public:
    struct Node {
        K key;
        Node *left = nullptr;
        Node *right = nullptr;
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, void *context);

    SplayTree() = default;

    /** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
    ~SplayTree() {
        while (top != nullptr) {
            if (top->left != nullptr) {
                top = turn_right(top);
            } else {
                Node *right = top->right;
                delete top;
                top = right;
            }
        }
    }

    SplayTree(const SplayTree &) = delete;
    SplayTree &operator=(const SplayTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /**
     * Is the key in the tree? It comes to the top, or else a neighbour does, so this is not a const function.
     * Best O(1), average O(log n), worst O(n).
     */
    bool contains(const K &key) {
        top = splay(top, key);
        return top != nullptr && !(top->key < key) && !(key < top->key);
    }

    /** Insertion: a neighbour comes to the top, and the new key goes above it. False if it was there. */
    bool insert(const K &key) {
        if (contains(key)) {
            return false;
        }
        Node *node = new Node{key};
        if (top != nullptr && key < top->key) {
            node->left = top->left;
            node->right = top;
            top->left = nullptr;
        } else if (top != nullptr) {
            node->left = top;
            node->right = top->right;
            top->right = nullptr;
        }
        top = node;
        count++;
        return true;
    }

    /** Removal: the key comes to the top, is taken off, and its two sides are joined. False if it was not there. */
    bool remove(const K &key) {
        if (!contains(key)) {
            return false;
        }
        Node *gone = top;
        top = splay(gone->left, key);           /* the largest of the smaller keys, with nothing on its right */
        if (top == nullptr) {
            top = gone->right;
        } else {
            top->right = gone->right;
        }
        delete gone;
        count--;
        return true;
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
    /** The left node comes up, and the top node goes down on its right. */
    static Node *turn_right(Node *node) {
        Node *up = node->left;
        node->left = up->right;
        up->right = node;
        return up;
    }

    /** The right node comes up, and the top node goes down on its left. */
    static Node *turn_left(Node *node) {
        Node *up = node->right;
        node->right = up->left;
        up->left = node;
        return up;
    }

    /** Brings a key, or the last one on the way to it, to the top of a part, and returns the new top. */
    static Node *splay(Node *node, const K &key) {
        if (node == nullptr) {
            return nullptr;
        }
        Node *smaller = nullptr, *larger = nullptr;         /* the two trees that are being collected */
        Node **smaller_end = &smaller, **larger_end = &larger;
        while (true) {
            if (key < node->key && node->left != nullptr) {
                if (key < node->left->key) {
                    node = turn_right(node);    /* twice to the left: this turn is what halves the path */
                    if (node->left == nullptr) {
                        break;
                    }
                }
                *larger_end = node;             /* the node and its right side are larger than the key */
                larger_end = &node->left;
                node = node->left;
            } else if (node->key < key && node->right != nullptr) {
                if (node->right->key < key) {
                    node = turn_left(node);
                    if (node->right == nullptr) {
                        break;
                    }
                }
                *smaller_end = node;
                smaller_end = &node->right;
                node = node->right;
            } else {
                break;
            }
        }
        *smaller_end = node->left;
        *larger_end = node->right;
        node->left = smaller;
        node->right = larger;
        return node;
    }

    Node *top = nullptr;
    int count = 0;
};

#endif
