/**
 * A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.
 *
 * Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in
 * any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only
 * one possible shape, the one a plain search tree would have if the keys had arrived in the order of their
 * numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever
 * order the keys really arrived in.
 *
 * Insertion splits a part in two, the smaller and the larger keys, and removal merges two parts.
 * Both are written recursively, one call for each row.
 *
 * The key type needs only <. Two keys are equal when neither is smaller.
 */
#ifndef TREAP_HPP
#define TREAP_HPP

template <typename K>
class Treap {
public:
    struct Node {
        K key;
        int draw;                   /* the number drawn: no node below this one has a higher one */
        Node *left = nullptr;
        Node *right = nullptr;
    };

    /** Called with each key of a walk, in order. context is whatever the caller passed in. */
    using Visit = void (*)(const K &key, void *context);

    Treap() = default;

    /** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
    ~Treap() {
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

    Treap(const Treap &) = delete;
    Treap &operator=(const Treap &) = delete;

    const Node *root() const {
        return top;
    }

    int size() const {
        return count;
    }

    /** Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
    bool contains(const K &key) const {
        return contains(top, key);
    }

    /** Insertion, with a number drawn at random. False if the key was there. Average O(log n), worst O(n). */
    bool insert(const K &key) {
        random ^= random << 13;                 /* xorshift: a small generator of random-looking numbers */
        random ^= random >> 17;
        random ^= random << 5;
        return insert(key, static_cast<int>(random & 0x7fffffff));
    }

    /** Insertion, with a number that the caller has drawn. */
    bool insert(const K &key, int draw) {
        if (contains(key)) {
            return false;
        }
        insert(top, new Node{key, draw});
        count++;
        return true;
    }

    /** Removal: the two sides of the node are merged, and take its place. False if the key was not there. */
    bool remove(const K &key) {
        Node **place = find(&top, key);
        Node *gone = *place;
        if (gone == nullptr) {
            return false;
        }
        *place = merge(gone->left, gone->right);
        delete gone;
        count--;
        return true;
    }

    /** Every key in order, by an in-order walk. O(n). */
    void in_order(Visit visit, void *context) const {
        in_order(top, visit, context);
    }

private:
    static bool contains(const Node *node, const K &key) {
        if (node == nullptr) {                  /* base case: an empty part holds nothing */
            return false;
        }
        if (key < node->key) {
            return contains(node->left, key);
        }
        return !(node->key < key) || contains(node->right, key);
    }

    /** The address of the pointer to the key's node, or of an empty pointer when it is not there. */
    static Node **find(Node **place, const K &key) {
        if (*place == nullptr) {
            return place;
        }
        if (key < (*place)->key) {
            return find(&(*place)->left, key);
        }
        return (*place)->key < key ? find(&(*place)->right, key) : place;
    }

    static void insert(Node *&place, Node *fresh) {
        if (place == nullptr || place->draw < fresh->draw) {
            split(place, fresh->key, fresh->left, fresh->right);    /* everything here goes below the new node */
            place = fresh;
        } else {
            insert(fresh->key < place->key ? place->left : place->right, fresh);
        }
    }

    /** Splits a part into the keys that are smaller than the given one, and those that are larger. */
    static void split(Node *part, const K &key, Node *&smaller, Node *&larger) {
        if (part == nullptr) {
            smaller = larger = nullptr;
        } else if (part->key < key) {           /* the node and its left side are smaller; only its right is split */
            smaller = part;
            split(part->right, key, part->right, larger);
        } else {
            larger = part;
            split(part->left, key, smaller, part->left);
        }
    }

    /** Merges two parts, where every key of the first is smaller than every key of the second. */
    static Node *merge(Node *smaller, Node *larger) {
        if (smaller == nullptr || larger == nullptr) {
            return smaller == nullptr ? larger : smaller;
        }
        if (smaller->draw > larger->draw) {
            smaller->right = merge(smaller->right, larger);
            return smaller;
        }
        larger->left = merge(smaller, larger->left);
        return larger;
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
    unsigned random = 2026;
};

#endif
