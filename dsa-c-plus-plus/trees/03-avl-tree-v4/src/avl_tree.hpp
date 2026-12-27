/**
 * An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors,
 * Adelson-Velsky and Landis.
 *
 * At every node the left and right sides may differ in height by one row at most. An insertion or a removal
 * can break that rule only on the path it took, so on the way back up each node on the path is checked, and
 * turned if one side has become two rows higher. The tree therefore never has more than about
 * 1.44 x log2(n) rows, whatever order the keys arrive in.
 *
 * Written recursively, the way back up costs nothing extra: each call checks its own node after the call
 * below it returns.
 *
 * The key type needs only <. Two keys are equal when neither is smaller.
 */
#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

template <typename K>
class AvlTree {
public:
    struct Node {
        K key;
        Node *left = nullptr;
        Node *right = nullptr;
        int height = 1;             /* the rows from here down */
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, void *context);

    AvlTree() = default;

    ~AvlTree() {
        destroy(top);
    }

    AvlTree(const AvlTree &) = delete;
    AvlTree &operator=(const AvlTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** The number of rows. O(1), since every node knows its own. */
    int height() const {
        return height(top);
    }

    /** Is the key in the tree? Best O(1), average and worst O(log n). */
    bool contains(const K &key) const {
        return contains(top, key);
    }

    /** Insertion: as in any search tree, then the path is checked. False if the key was there. O(log n). */
    bool insert(const K &key) {
        return insert(top, key);
    }

    /**
     * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
     * removed instead. Then the path is checked. False if the key was not there. O(log n).
     */
    bool remove(const K &key) {
        return remove(top, key);
    }

    /** Every key in order, by an in-order walk. O(n). */
    void in_order(Visit visit, void *context) const {
        in_order(top, visit, context);
    }

private:
    static int height(const Node *node) {
        return node == nullptr ? 0 : node->height;
    }

    static void measure(Node *node) {
        int left = height(node->left), right = height(node->right);
        node->height = 1 + (left > right ? left : right);
    }

    /** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
    static void turn_right(Node *&place) {
        Node *down = place, *up = down->left;
        down->left = up->right;
        up->right = down;
        measure(down);
        measure(up);
        place = up;
    }

    /** The right node comes up, and the top node goes down on its left. */
    static void turn_left(Node *&place) {
        Node *down = place, *up = down->right;
        down->right = up->left;
        up->left = down;
        measure(down);
        measure(up);
        place = up;
    }

    /** Makes a part even again when one side is two rows higher than the other. O(1). */
    static void make_even(Node *&place) {
        int difference = height(place->left) - height(place->right);
        if (difference > 1) {
            if (height(place->left->left) < height(place->left->right)) {
                turn_left(place->left);         /* the extra row is on the inside: turn it outside first */
            }
            turn_right(place);
        } else if (difference < -1) {
            if (height(place->right->right) < height(place->right->left)) {
                turn_right(place->right);
            }
            turn_left(place);
        } else {
            measure(place);
        }
    }

    /** Deletes a node that has at most one side, and puts that side in its place. */
    void take_out(Node *&place) {
        Node *gone = place;
        place = gone->left != nullptr ? gone->left : gone->right;
        delete gone;
        count--;
    }

    /** Recursive in every version: the tree is never high enough for that to matter. */
    static void destroy(Node *node) {
        if (node != nullptr) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

    static bool contains(const Node *node, const K &key) {
        if (node == nullptr) {                  /* base case: an empty part holds nothing */
            return false;
        }
        if (key < node->key) {
            return contains(node->left, key);
        }
        return !(node->key < key) || contains(node->right, key);
    }

    bool insert(Node *&place, const K &key) {
        if (place == nullptr) {
            place = new Node{key};
            count++;
            return true;
        }
        bool added = key < place->key ? insert(place->left, key) : place->key < key && insert(place->right, key);
        make_even(place);
        return added;
    }

    bool remove(Node *&place, const K &key) {
        if (place == nullptr) {
            return false;
        }
        bool removed = true;
        if (key < place->key) {
            removed = remove(place->left, key);
        } else if (place->key < key) {
            removed = remove(place->right, key);
        } else if (place->left != nullptr && place->right != nullptr) {
            place->key = remove_smallest(place->right);
        } else {
            take_out(place);
            return true;
        }
        make_even(place);
        return removed;
    }

    /** Takes the smallest key out of a part that is not empty, and returns it. */
    K remove_smallest(Node *&place) {
        if (place->left == nullptr) {
            K key = place->key;
            take_out(place);
            return key;
        }
        K key = remove_smallest(place->left);
        make_even(place);
        return key;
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
