/**
 * A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.
 *
 * Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of
 * a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.
 */
#ifndef ROPE_HPP
#define ROPE_HPP

#include <memory>
#include <string>

class Rope {
public:
    /** At the bottom a piece of the text, and above that a joint with two nodes below it. */
    struct Node {
        std::shared_ptr<const std::string> source;      /* a piece is a window on some text that was typed once: */
        int start = 0;              /* these letters stay where they are, and only the window changes */
        int length = 0;             /* the letters of the piece, or of all pieces below the joint */
        int pieces = 1;
        Node *left = nullptr;       /* nullptr in a piece */
        Node *right = nullptr;
        Node *above = nullptr;

        void hang(Node *new_left, Node *new_right);
        Node *cut(int letters);
        bool leans() const;

        std::string text() const {
            return source->substr(static_cast<size_t>(start), static_cast<size_t>(length));
        }
    };

    explicit Rope(const std::string &text) {
        insert(0, text);
    }

    ~Rope();

    Rope(const Rope &) = delete;
    Rope &operator=(const Rope &) = delete;

    int length() const {
        return top_node == nullptr ? 0 : top_node->length;
    }

    int pieces() const {
        return top_node == nullptr ? 0 : top_node->pieces;
    }

    const Node *top() const {
        return top_node;
    }

    char at(int place) const;
    void insert(int place, const std::string &text);
    void erase(int from, int to);
    std::string text() const;

private:
    Node *find(int place) const;
    void replace(Node *above, Node *old, Node *node);
    void remove(Node *piece);
    void settle(Node *node);

    Node *top_node = nullptr;       /* nullptr when there is no text */
};

#endif
