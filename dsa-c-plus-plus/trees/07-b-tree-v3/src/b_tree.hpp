/**
 * A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.
 *
 * When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few rows and
 * wide nodes. Here a node holds up to most keys in order, and between any two of them is the way down to the
 * keys that lie between those two.
 *
 * A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its lowest
 * nodes are always in the same row. Every node but the top one is kept nearly half full or more, so there are
 * never more than about log2(n) / log2(most / 2) rows.
 *
 * Written with loops that go down once. A node is made ready before going down into it, so nothing has to be
 * put right on the way back.
 *
 * The key type needs < and a default value, for the places that are not used yet.
 */
#ifndef B_TREE_HPP
#define B_TREE_HPP

#include <stdexcept>

template <typename K>
class BTree {
public:
    /** Several keys in order, and a node below on each side of every key. */
    struct Node {
        const bool leaf;            /* true in the lowest row, where there is nothing below */
        int count = 0;
        K *keys;
        Node **below;               /* below[i] is on the left of keys[i], and below[count] is the last */

        Node(int most, bool leaf) : leaf(leaf), keys(new K[most]()), below(leaf ? nullptr : new Node *[most + 1]()) {
        }

        ~Node() {
            for (int i = 0; !leaf && i <= count; i++) {
                delete below[i];
            }
            delete[] below;
            delete[] keys;
        }

        Node(const Node &) = delete;
        Node &operator=(const Node &) = delete;

    private:
        friend class BTree;

        void insert_key(int i, const K &key) {
            for (int j = count; j > i; j--) {
                keys[j] = keys[j - 1];
            }
            keys[i] = key;
            count++;
        }

        K remove_key(int i) {
            K key = keys[i];
            count--;
            for (int j = i; j < count; j++) {
                keys[j] = keys[j + 1];
            }
            return key;
        }

        /** Puts a node at place i. Call it after insert_key, when count has already gone up. */
        void insert_below(int i, Node *node) {
            for (int j = count; j > i; j--) {
                below[j] = below[j - 1];
            }
            below[i] = node;
        }

        /** Takes out the node at place i. Call it after remove_key, when count has already gone down. */
        Node *remove_below(int i) {
            Node *node = below[i];
            for (int j = i; j <= count; j++) {
                below[j] = below[j + 1];
            }
            return node;
        }
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, void *context);

    /** most is the most keys in one node: an odd number, 3 or more. */
    explicit BTree(int most) : most(most), fewest(most / 2) {
        if (most < 3 || most % 2 == 0) {
            throw std::invalid_argument("a node must hold an odd number of keys, 3 or more");
        }
        top = new Node(most, true);
    }

    ~BTree() {
        delete top;
    }

    BTree(const BTree &) = delete;
    BTree &operator=(const BTree &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return total;
    }

    /** The number of rows, the same on every way down. O(log n). */
    int height() const {
        int rows = 1;
        for (const Node *node = top; !node->leaf; node = node->below[0]) {
            rows++;
        }
        return rows;
    }

    /** Is the key in the tree? O(log n) keys compared, in at most one node of each row. */
    bool contains(const K &key) const {
        const Node *node = top;
        while (true) {
            int i = place_of(node, key);
            if (is_at(node, i, key)) {
                return true;
            }
            if (node->leaf) {
                return false;
            }
            node = node->below[i];
        }
    }

    /**
     * Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes.
     * False if the key was there.
     */
    bool insert(const K &key) {
        if (top->count == most) {               /* the only way the tree gets a new row */
            Node *higher = new Node(most, false);
            higher->below[0] = top;
            top = higher;
            split(top, 0);
        }
        Node *node = top;
        while (true) {
            int i = place_of(node, key);
            if (is_at(node, i, key)) {
                return false;
            }
            if (node->leaf) {
                node->insert_key(i, key);
                total++;
                return true;
            }
            if (node->below[i]->count == most) {
                split(node, i);                 /* a new key is now at place i: look at this node again */
            } else {
                node = node->below[i];
            }
        }
    }

    /**
     * Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is
     * then removed instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes.
     * False if the key was not there.
     */
    bool remove(const K &key) {
        bool removed = remove(top, key);
        if (top->count == 0 && !top->leaf) {    /* the only way the tree loses a row */
            Node *gone = top;
            top = gone->below[0];
            gone->below[0] = nullptr;
            delete gone;
        }
        return removed;
    }

    /** Every key in order: what is below on the left of each key, then the key itself. O(n). */
    void in_order(Visit visit, void *context) const {
        const Node *path[MOST_ROWS] = {top};
        int next[MOST_ROWS] = {0};              /* the next key to visit in each node of the path */
        int row = 0;
        while (row >= 0) {
            const Node *node = path[row];
            if (!node->leaf) {                  /* down on the left of the next key, as far as possible */
                path[row + 1] = node->below[next[row]];
                next[++row] = 0;
                continue;
            }
            for (int i = 0; i < node->count; i++) {
                visit(node->keys[i], context);
            }
            row--;
            while (row >= 0 && next[row] == path[row]->count) {
                row--;                          /* this node is finished */
            }
            if (row >= 0) {
                visit(path[row]->keys[next[row]++], context);
            }
        }
    }

private:
    /** More rows than any tree with an int number of keys can have. */
    static constexpr int MOST_ROWS = 34;

    /** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
    static int place_of(const Node *node, const K &key) {
        int from = 0, to = node->count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (node->keys[middle] < key) {
                from = middle + 1;
            } else {
                to = middle;
            }
        }
        return from;
    }

    /** Is the key at the place where place_of says it must be? */
    static bool is_at(const Node *node, int i, const K &key) {
        return i < node->count && !(key < node->keys[i]);
    }

    /** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
    void split(Node *above, int i) {
        Node *full = above->below[i];
        Node *right = new Node(most, full->leaf);
        for (int j = 0; j < fewest; j++) {
            right->keys[j] = full->keys[fewest + 1 + j];
        }
        for (int j = 0; !full->leaf && j <= fewest; j++) {
            right->below[j] = full->below[fewest + 1 + j];
        }
        right->count = full->count = fewest;
        above->insert_key(i, full->keys[fewest]);
        above->insert_below(i + 1, right);
    }

    /** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
    static void join(Node *above, int i) {
        Node *left = above->below[i];
        left->keys[left->count++] = above->remove_key(i);
        Node *right = above->remove_below(i + 1);
        for (int j = 0; j < right->count; j++) {
            left->keys[left->count + j] = right->keys[j];
        }
        for (int j = 0; !left->leaf && j <= right->count; j++) {
            left->below[left->count + j] = right->below[j];
            right->below[j] = nullptr;
        }
        left->count += right->count;
        delete right;
    }

    /** Gives the node at place i one more key: from a neighbour if one has a key to spare, or else by joining two nodes. */
    void refill(Node *above, int i) const {
        Node *node = above->below[i];
        if (i > 0 && above->below[i - 1]->count > fewest) {
            Node *left = above->below[i - 1];
            node->insert_key(0, above->keys[i - 1]);
            above->keys[i - 1] = left->remove_key(left->count - 1);
            if (!node->leaf) {
                node->insert_below(0, left->below[left->count + 1]);
            }
        } else if (i < above->count && above->below[i + 1]->count > fewest) {
            Node *right = above->below[i + 1];
            node->insert_key(node->count, above->keys[i]);
            above->keys[i] = right->remove_key(0);
            if (!node->leaf) {
                node->below[node->count] = right->remove_below(0);
            }
        } else {
            join(above, i < above->count ? i : i - 1);
        }
    }

    static const K &largest(const Node *node) {
        while (!node->leaf) {
            node = node->below[node->count];
        }
        return node->keys[node->count - 1];
    }

    static const K &smallest(const Node *node) {
        while (!node->leaf) {
            node = node->below[0];
        }
        return node->keys[0];
    }

    /** The key is passed by value, because it changes when another key is removed in its place. */
    bool remove(Node *node, K key) {
        while (true) {
            int i = place_of(node, key);
            bool found = is_at(node, i, key);
            if (node->leaf) {                   /* keys are only ever taken from the lowest row */
                if (found) {
                    node->remove_key(i);
                    total--;
                }
                return found;
            }
            if (found && node->below[i]->count > fewest) {
                key = node->keys[i] = largest(node->below[i]);
            } else if (found && node->below[i + 1]->count > fewest) {
                key = node->keys[i] = smallest(node->below[i + 1]);
                i++;
            } else if (found) {
                join(node, i);
            } else if (node->below[i]->count == fewest) {
                refill(node, i);
                i = place_of(node, key);        /* the keys of this node may have changed */
            }
            node = node->below[i];
        }
    }

    const int most;
    const int fewest;               /* the fewest keys in any node but the top one */
    Node *top = nullptr;
    int total = 0;
};

#endif
