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
 * Both are written with a loop that goes down once.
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
        Node **place = &top;
        while (*place != nullptr && (*place)->draw >= draw) {       /* these stay above the new node */
            place = key < (*place)->key ? &(*place)->left : &(*place)->right;
        }
        Node *fresh = new Node{key, draw};
        split(*place, key, fresh->left, fresh->right);
        *place = fresh;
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
        merge(place, gone->left, gone->right);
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
    /** The address of the pointer to the key's node, or of an empty pointer when it is not there. */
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

    /** Splits a part into the keys that are smaller than the given one, and those that are larger. */
    static void split(Node *part, const K &key, Node *&smaller, Node *&larger) {
        Node **smaller_end = &smaller, **larger_end = &larger;
        while (part != nullptr) {
            if (part->key < key) {              /* the node and its left side are smaller; only its right is split */
                *smaller_end = part;
                smaller_end = &part->right;
                part = part->right;
            } else {
                *larger_end = part;
                larger_end = &part->left;
                part = part->left;
            }
        }
        *smaller_end = *larger_end = nullptr;
    }

    /** Merges two parts into a place, where every key of the first is smaller than every key of the second. */
    static void merge(Node **place, Node *smaller, Node *larger) {
        while (smaller != nullptr && larger != nullptr) {
            if (smaller->draw > larger->draw) {
                *place = smaller;
                place = &smaller->right;
                smaller = smaller->right;
            } else {
                *place = larger;
                place = &larger->left;
                larger = larger->left;
            }
        }
        *place = smaller == nullptr ? larger : smaller;
    }

    Node *top = nullptr;
    int count = 0;
    unsigned random = 2026;
};

#endif
