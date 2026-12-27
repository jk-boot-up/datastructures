/**
 * A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.
 *
 * The pages above hold only signposts: keys that say which page to open. To read everything between two keys,
 * go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and
 * down between its rows for that.
 *
 * A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up
 * as a signpost, and the entry itself stays below.
 *
 * Going down is written recursively, with one call for each row. Reading along the lowest row is a loop even
 * here, because a call for every page would need a call stack as long as the range.
 *
 * The key type needs <, and both types need a default value, for the places that are not used yet.
 */
#ifndef B_PLUS_TREE_HPP
#define B_PLUS_TREE_HPP

#include <stdexcept>

template <typename K, typename V>
class BPlusTree {
public:
    /** A page: entries in order in the lowest row, or signposts to other pages in the rows above. */
    struct Node {
        const bool leaf;            /* true in the lowest row */
        int count = 0;
        K *keys;
        V *values;                 /* on a leaf: values[i] belongs to keys[i] */
        Node **below;               /* elsewhere: below[i] has the keys smaller than keys[i], and not smaller than keys[i - 1] */
        Node *next = nullptr;       /* on a leaf: the next page of the lowest row */

        Node(int most, bool leaf) : leaf(leaf), keys(new K[most]()), values(leaf ? new V[most]() : nullptr),
                below(leaf ? nullptr : new Node *[most + 1]()) {
        }

        ~Node() {
            for (int i = 0; !leaf && i <= count; i++) {
                delete below[i];
            }
            delete[] below;
            delete[] values;
            delete[] keys;
        }

        Node(const Node &) = delete;
        Node &operator=(const Node &) = delete;

    private:
        friend class BPlusTree;

        /** Moves the keys from place i on, and on a leaf their values, to make a gap for one more. */
        void make_room(int i) {
            for (int j = count; j > i; j--) {
                keys[j] = keys[j - 1];
                if (leaf) {
                    values[j] = values[j - 1];
                }
            }
            count++;
        }

        void insert_entry(int i, const K &key, const V &value) {
            make_room(i);
            keys[i] = key;
            values[i] = value;
        }

        /** Puts a signpost at place i, and the page it points to on its right. */
        void insert_sign(int i, const K &key, Node *right) {
            make_room(i);
            keys[i] = key;
            for (int j = count; j > i + 1; j--) {
                below[j] = below[j - 1];
            }
            below[i + 1] = right;
        }

        /** Takes out key i, and on a leaf its value. */
        void remove_key(int i) {
            count--;
            for (int j = i; j < count; j++) {
                keys[j] = keys[j + 1];
                if (leaf) {
                    values[j] = values[j + 1];
                }
            }
        }

        /** Takes out the page at place i. Call it after remove_key, when count has already gone down. */
        void remove_below(int i) {
            for (int j = i; j <= count; j++) {
                below[j] = below[j + 1];
            }
        }
    };

    /** Called with each entry of a range, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, const V &value, void *context);

    /** most is the most keys on one page: an odd number, 3 or more. */
    explicit BPlusTree(int most) : most(most), fewest(most / 2) {
        if (most < 3 || most % 2 == 0) {
            throw std::invalid_argument("a page must hold an odd number of keys, 3 or more");
        }
        top = new Node(most, true);
    }

    ~BPlusTree() {
        delete top;
    }

    BPlusTree(const BPlusTree &) = delete;
    BPlusTree &operator=(const BPlusTree &) = delete;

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

    /** The value that belongs to a key, or nullptr. O(log n): always one page in each row. */
    const V *get(const K &key) const {
        const Node *leaf = leaf_for(top, key);
        int i = place_of(leaf, key);
        return is_at(leaf, i, key) ? &leaf->values[i] : nullptr;
    }

    /**
     * Shows a visitor every entry from one key to another, both included, in order, and returns how many there
     * were. O(log n) to find the first, and then one page after another.
     */
    int range(const K &from, const K &to, Visit visit, void *context) const {
        int found = 0;
        const Node *leaf = leaf_for(top, from);
        for (int i = place_of(leaf, from); leaf != nullptr; leaf = leaf->next, i = 0) {
            for (; i < leaf->count; i++, found++) {
                if (to < leaf->keys[i]) {
                    return found;
                }
                visit(leaf->keys[i], leaf->values[i], context);
            }
        }
        return found;
    }

    /**
     * Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages.
     * True if the key is new.
     */
    bool put(const K &key, const V &value) {
        if (top->count == most) {               /* the only way the tree gets a new row */
            Node *higher = new Node(most, false);
            higher->below[0] = top;
            top = higher;
            split(top, 0);
        }
        return put(top, key, value);
    }

    /**
     * Removal, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on
     * the way that hold the fewest keys allowed get one more first. O(log n) pages. False if the key was not there.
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

private:
    bool put_on_leaf(Node *leaf, const K &key, const V &value) {
        int i = place_of(leaf, key);
        if (is_at(leaf, i, key)) {
            leaf->values[i] = value;
            return false;
        }
        leaf->insert_entry(i, key, value);
        total++;
        return true;
    }

    bool remove_from_leaf(Node *leaf, const K &key) {
        int i = place_of(leaf, key);
        if (!is_at(leaf, i, key)) {
            return false;
        }
        leaf->remove_key(i);
        total--;
        return true;
    }

    static const Node *leaf_for(const Node *node, const K &key) {
        return node->leaf ? node : leaf_for(node->below[way_for(node, key)], key);
    }

    bool put(Node *node, const K &key, const V &value) {
        if (node->leaf) {                       /* base case: entries are only in the lowest row */
            return put_on_leaf(node, key, value);
        }
        int i = way_for(node, key);
        if (node->below[i]->count == most) {
            split(node, i);
            i = way_for(node, key);             /* there is one signpost more now */
        }
        return put(node->below[i], key, value);
    }

    bool remove(Node *node, const K &key) {
        if (node->leaf) {
            return remove_from_leaf(node, key);
        }
        int i = way_for(node, key);
        if (node->below[i]->count == fewest) {
            refill(node, i);
            i = way_for(node, key);             /* the signposts may have changed */
        }
        return remove(node->below[i], key);
    }

    /** On a leaf: the place of the first key that is not smaller than the one sought, by halving. */
    static int place_of(const Node *leaf, const K &key) {
        int from = 0, to = leaf->count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (leaf->keys[middle] < key) {
                from = middle + 1;
            } else {
                to = middle;
            }
        }
        return from;
    }

    /** Is the key at the place where place_of says it must be? */
    static bool is_at(const Node *leaf, int i, const K &key) {
        return i < leaf->count && !(key < leaf->keys[i]);
    }

    /** On a page of signposts: which page to open for a key. It is right of every signpost that is not larger. */
    static int way_for(const Node *node, const K &key) {
        int from = 0, to = node->count;
        while (from < to) {
            int middle = (from + to) / 2;
            if (key < node->keys[middle]) {
                to = middle;
            } else {
                from = middle + 1;
            }
        }
        return from;
    }

    /** Splits the full page at place i below another. */
    void split(Node *above, int i) {
        Node *left = above->below[i];
        Node *right = new Node(most, left->leaf);
        int start = left->leaf ? fewest : fewest + 1;       /* a signpost in the middle moves up; an entry is copied */
        for (int j = start; j < most; j++) {
            right->keys[j - start] = left->keys[j];
            if (left->leaf) {
                right->values[j - start] = left->values[j];
            }
        }
        for (int j = start; !left->leaf && j <= most; j++) {
            right->below[j - start] = left->below[j];
        }
        right->count = most - start;
        above->insert_sign(i, left->keys[fewest], right);
        left->count = fewest;
        right->next = left->next;
        left->next = left->leaf ? right : nullptr;
    }

    /** Joins the pages on both sides of signpost i. Both hold the fewest keys allowed. */
    static void join(Node *above, int i) {
        Node *left = above->below[i], *right = above->below[i + 1];
        if (!left->leaf) {
            left->keys[left->count++] = above->keys[i];
        }
        for (int j = 0; j < right->count; j++) {
            left->keys[left->count + j] = right->keys[j];
            if (left->leaf) {
                left->values[left->count + j] = right->values[j];
            }
        }
        for (int j = 0; !left->leaf && j <= right->count; j++) {
            left->below[left->count + j] = right->below[j];
            right->below[j] = nullptr;
        }
        left->count += right->count;
        left->next = right->next;
        above->remove_key(i);
        above->remove_below(i + 1);
        delete right;
    }

    /** Gives the page at place i one more key: from a neighbour if one has a key to spare, or else by joining two pages. */
    void refill(Node *above, int i) const {
        Node *node = above->below[i];
        if (i > 0 && above->below[i - 1]->count > fewest) {
            Node *left = above->below[i - 1];
            int last = left->count - 1;
            node->make_room(0);
            if (node->leaf) {
                node->keys[0] = left->keys[last];
                node->values[0] = left->values[last];
            } else {
                node->keys[0] = above->keys[i - 1];
                for (int j = node->count; j > 0; j--) {
                    node->below[j] = node->below[j - 1];
                }
                node->below[0] = left->below[last + 1];
            }
            above->keys[i - 1] = left->keys[last];
            left->remove_key(last);
        } else if (i < above->count && above->below[i + 1]->count > fewest) {
            Node *right = above->below[i + 1];
            if (node->leaf) {
                node->insert_entry(node->count, right->keys[0], right->values[0]);
                right->remove_key(0);
                above->keys[i] = right->keys[0];
            } else {
                node->insert_sign(node->count, above->keys[i], right->below[0]);
                above->keys[i] = right->keys[0];
                right->remove_key(0);
                right->remove_below(0);
            }
        } else {
            join(above, i < above->count ? i : i - 1);
        }
    }

    const int most;
    const int fewest;               /* the fewest keys on any page but the top one */
    Node *top = nullptr;
    int total = 0;
};

#endif
