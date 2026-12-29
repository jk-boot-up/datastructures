# Rope in C++

**A long text in many pieces: an edit changes a few nodes and never moves a letter.**

![Rope](docs/images/structure.svg)

A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.

Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.

## The example

Editing a whole novel without copying it each time. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A word is missing in a novel | in one long row of letters, a new word on the first page pushes all letters of the novel on |
| A text in pieces | The fox ran home at night. |
| Finding a letter | what is at place 8? below the top there are 8 letters on the left, places 0 to 7 |
| Deleting a word | the word home goes, from place 16 up to 21 |
| Never leaning to one side | eight more words, each put in at the end |
| Good days and bad days | a novel of 100,000 letters in one piece: a letter is found after 0 steps |

- **[The story, step by step](docs/rope-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `at` | One letter of the text. O(log p) for p pieces. |
| `insert` | Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. |
| `erase` | Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. |
| `text` | The whole text. O(n) for the letters, and the way through all the pieces. |

The demo measures it, and prints:

```text
letters all over the novel are found after: best 9, average 11.4, worst 15 steps
at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)
insert: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew
space: O(n + p), the letters that were typed, and two nodes for each piece
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `at`

```cpp
/** One letter of the text. O(log p) for p pieces. */
char Rope::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    return letter_at(top_node, place);
}
```

From [rope.cpp](src/rope.cpp).

### `insert`

```cpp
/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. */
void Rope::insert(int place, const std::string &text) {
    if (place < 0 || place > length()) {
        throw std::out_of_range("no such place in the text");
    }
    if (text.empty()) {
        return;
    }
    top_node = put_in(top_node, place, new_piece(text));
}
```

From [rope.cpp](src/rope.cpp).

### `erase`

```cpp
/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
void Rope::erase(int from, int to) {
    if (from < 0 || to < from || to > length()) {
        throw std::out_of_range("no such places in the text");
    }
    top_node = take_out(top_node, from, to);
}
```

From [rope.cpp](src/rope.cpp).

### `text`

```cpp
/** The whole text. O(n) for the letters, and the way through all the pieces. */
std::string Rope::text() const {
    std::string out;
    write(top_node, out);
    return out;
}
```

From [rope.cpp](src/rope.cpp).

### The functions they use

```cpp
/** Cuts a piece in two: this one keeps the first letters, and the rest is returned. */
Node *Node::cut(int letters) {
    Node *rest = new Node;
    rest->source = source;
    rest->start = start + letters;
    rest->length = length - letters;
    length = letters;
    return rest;
}
```

```cpp
/** Writes down all pieces from left to right, and the joint behind each of them. Returns how many pieces there are so far. */
static size_t gather(Node *node, std::vector<Node *> &pieces, std::vector<Node *> &joints, size_t n) {
    if (node->left == nullptr) {
        pieces[n] = node;
        return n + 1;
    }
    n = gather(node->left, pieces, joints, n);
    joints[n - 1] = node;
    return gather(node->right, pieces, joints, n);
}
```

```cpp
/** Hangs the pieces below a joint anew when it leans to one side. */
static Node *settled(Node *node) {
    if (!node->leans()) {
        return node;
    }
    size_t n = static_cast<size_t>(node->pieces);
    std::vector<Node *> pieces(n), joints(n);
    gather(node, pieces, joints, 0);
    return hang_in_halves(pieces, joints, 0, n);
}
```

```cpp
/** Returns what stands in the place of the node now. */
static Node *put_in(Node *node, int place, Node *piece) {
    if (node == nullptr) {
        return piece;
    }
    if (node->left == nullptr) {
        if (place == 0) {
            return new_joint(piece, node);
        }
        if (place == node->length) {
            return new_joint(node, piece);
        }
        Node *rest = node->cut(place);
        return new_joint(new_joint(node, piece), rest);
    }
    if (place < node->left->length) {
        node->hang(put_in(node->left, place, piece), node->right);
    } else {
        node->hang(node->left, put_in(node->right, place - node->left->length, piece));
    }
    return settled(node);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a writer who changes a sentence, and then a whole novel. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [rope.cpp](src/rope.cpp) | The edits of a rope, written recursively. |
| [rope.hpp](src/rope.hpp) | A long text in many pieces, joined by a tree. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_rope.cpp](tests/test_rope.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-rope-v1](../02-rope-v1) | with loops, for one type of element |
| **02-rope-v2** | recursively, for one type of element (this project) |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
