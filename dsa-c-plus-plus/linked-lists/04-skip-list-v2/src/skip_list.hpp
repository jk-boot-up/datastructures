/**
 * A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.
 *
 * Every node is on level 0, the ordinary sorted list. About half are also on level 1, a quarter on
 * level 2, and so on: a coin decides. A search starts on the highest level, moves forward while the
 * next key is smaller, then drops one level, and repeats: about log2(n) steps on average, and n in the
 * worst case, when the coin is unlucky.
 *
 * The search is written recursively, and each call makes one move: forward to the next node, or down
 * one level.
 */
#ifndef SKIP_LIST_HPP
#define SKIP_LIST_HPP

#include <stdexcept>
#include <string>

#include "coin.hpp"

class SkipList {
public:
    static const int MAX_LEVEL = 12;

    /** A node: a key, its value, and one forward pointer for each level it is on. */
    struct Node {
        int key;
        std::string value;
        int levels;
        Node **forward;

        Node(const int &k, const std::string &v, int n) : key(k), value(v), levels(n), forward(new Node *[n]()) {
        }

        ~Node() {
            delete[] forward;
        }

        Node(const Node &) = delete;
        Node &operator=(const Node &) = delete;
    };

    explicit SkipList(Coin c) : coin(c), top(new Node(int{}, std::string{}, MAX_LEVEL)) {
    }

    ~SkipList() {
        while (top != nullptr) {
            Node *next = top->forward[0];
            delete top;
            top = next;
        }
    }

    SkipList(const SkipList &) = delete;
    SkipList &operator=(const SkipList &) = delete;

    int size() const {
        return count;
    }

    /** The number of levels in use. */
    int levels() const {
        return level;
    }

    /** The node before the first, which holds the start of every level: for walking the list from outside. */
    const Node *head() const {
        return top;
    }

    /** Search: the address of the value stored for key, or nullptr. Best O(1), average O(log n), worst O(n). */
    const std::string *find(const int &key) const {
        const Node *found = find(top, level - 1, key);
        return holds(found, key) ? &found->value : nullptr;
    }

    /** Insertion: the coin decides how many levels the node is on; returns that. Average O(log n), worst O(n). */
    int insert(const int &key, const std::string &value) {
        int height = 1;
        while (height < MAX_LEVEL && coin.heads()) {
            height++;
        }
        insert_with_levels(key, value, height);
        return height;
    }

    /** Insertion with a chosen number of levels. The same key twice is refused. */
    void insert_with_levels(const int &key, const std::string &value, int height) {
        if (find(key) != nullptr) {
            throw std::invalid_argument("duplicate key");
        }
        if (height > level) {
            level = height;
        }
        Node *node = new Node(key, value, height);
        insert(top, level - 1, node);
        count++;
    }

    /** Deletion: unlinks the node from every level it is on. True if it was there. Average O(log n), worst O(n). */
    bool remove(const int &key) {
        Node *removed = unlink(top, level - 1, key);
        while (level > 1 && top->forward[level - 1] == nullptr) {
            level--;
        }
        if (removed == nullptr) {
            return false;
        }
        delete removed;
        count--;
        return true;
    }

private:
    static bool is_before(const Node *node, const int &key) {
        return node != nullptr && node->key < key;
    }

    static bool holds(const Node *node, const int &key) {
        return node != nullptr && node->key == key;
    }

    /** The first node on the bottom level whose key is not smaller. */
    static const Node *find(const Node *x, int i, const int &key) {
        if (is_before(x->forward[i], key)) {
            return find(x->forward[i], i, key);         /* forward on this level */
        }
        if (i > 0) {
            return find(x, i - 1, key);                 /* down one level */
        }
        return x->forward[0];                           /* base case: nowhere further to go */
    }

    static void insert(Node *x, int i, Node *node) {
        if (is_before(x->forward[i], node->key)) {
            insert(x->forward[i], i, node);
            return;
        }
        if (i < node->levels) {
            node->forward[i] = x->forward[i];           /* first the new node points on */
            x->forward[i] = node;                       /* then the node before it points to it */
        }
        if (i > 0) {
            insert(x, i - 1, node);
        }
    }

    /** Takes the key's node off level i and every level below, and returns it, or nullptr. */
    static Node *unlink(Node *x, int i, const int &key) {
        if (is_before(x->forward[i], key)) {
            return unlink(x->forward[i], i, key);
        }
        Node *found = holds(x->forward[i], key) ? x->forward[i] : nullptr;
        if (found != nullptr) {
            x->forward[i] = found->forward[i];
        }
        return i > 0 ? unlink(x, i - 1, key) : found;
    }

    Coin coin;
    Node *top;
    int level = 1;
    int count = 0;
};

#endif
