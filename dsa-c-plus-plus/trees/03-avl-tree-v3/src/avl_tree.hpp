/**
 * An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors,
 * Adelson-Velsky and Landis.
 *
 * At every node the left and right sides may differ in height by one row at most. An insertion or a removal
 * can break that rule only on the path it took, so on the way back up each node on the path is checked, and
 * turned if one side has become two rows higher. The tree therefore never has more than about
 * 1.44 x log2(n) rows, whatever order the keys arrive in.
 *
 * Written with loops, the path must be remembered, so that it can be followed back up.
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

    /** Insertion: as in any search tree, then the path is checked. False if the key was there. O(log n). */
    bool insert(const K &key) {
        Path path;
        Node **place = find(&top, key, path);
        if (*place != nullptr) {
            return false;
        }
        *place = new Node{key};
        count++;
        back_up(path);
        return true;
    }

    /**
     * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
     * removed instead. Then the path is checked. False if the key was not there. O(log n).
     */
    bool remove(const K &key) {
        Path path;
        Node **place = find(&top, key, path);
        Node *node = *place;
        if (node == nullptr) {
            return false;
        }
        if (node->left != nullptr && node->right != nullptr) {
            path.add(place);
            place = &node->right;
            while ((*place)->left != nullptr) {
                path.add(place);
                place = &(*place)->left;
            }
            node->key = (*place)->key;
        }
        take_out(*place);
        back_up(path);
        return true;
    }

    /** Every key in order, by an in-order walk. O(n). */
    void in_order(Visit visit, void *context) const {
        const Node *waiting[MOST_ROWS];
        int n = 0;
        const Node *node = top;
        while (node != nullptr || n > 0) {
            for (; node != nullptr; node = node->left) {
                waiting[n++] = node;
            }
            node = waiting[--n];
            visit(node->key, context);
            node = node->right;
        }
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

    /** More rows than any tree with an int number of keys can have. */
    static constexpr int MOST_ROWS = 48;

    /** The pointers followed on the way down, from the root's to the last. */
    struct Path {
        Node **places[MOST_ROWS];
        int length = 0;

        void add(Node **place) {
            places[length++] = place;
        }
    };

    /** The address of the pointer to the key's node, or of the empty pointer where the key belongs. */
    static Node **find(Node **place, const K &key, Path &path) {
        while (*place != nullptr) {
            bool left = key < (*place)->key;
            if (!left && !((*place)->key < key)) {
                break;
            }
            path.add(place);
            place = left ? &(*place)->left : &(*place)->right;
        }
        return place;
    }

    /** Follows a path back up, making each node on it even. */
    static void back_up(Path &path) {
        while (path.length > 0) {
            make_even(*path.places[--path.length]);
        }
    }

    Node *top = nullptr;
    int count = 0;
};

#endif
