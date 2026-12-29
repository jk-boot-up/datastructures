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

- **[The story, step by step](docs/rope-v1-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `at`

```cpp
/** One letter of the text. O(log p) for p pieces. */
char Rope::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    const Node *piece = find(place);
    return (*piece->source)[static_cast<size_t>(piece->start + place - letters_before(piece))];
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
    Node *piece = new_piece(text);
    if (top_node == nullptr) {
        top_node = piece;
        return;
    }
    Node *old = find(place), *above = old->above, *joint;
    int inside = place - letters_before(old);
    if (inside == 0) {
        joint = new_joint(piece, old);
    } else if (inside == old->length) {
        joint = new_joint(old, piece);
    } else {
        Node *rest = old->cut(inside);
        joint = new_joint(new_joint(old, piece), rest);
    }
    replace(above, old, joint);
    settle(above);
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
    while (from < to) {                             /* one piece after another */
        Node *piece = find(from), *above = piece->above;
        int inside = from - letters_before(piece);
        int gone = std::min(to - from, piece->length - inside);
        if (gone == piece->length) {
            remove(piece);
        } else if (inside > 0 && inside + gone < piece->length) {
            Node *rest = piece->cut(inside + gone); /* from the middle: a piece on each side is left */
            piece->length = inside;
            replace(above, piece, new_joint(piece, rest));
            settle(above);
        } else {
            piece->start += inside == 0 ? gone : 0; /* from an end: the window gets smaller */
            piece->length -= gone;
            settle(above);
        }
        to -= gone;
    }
}
```

From [rope.cpp](src/rope.cpp).

### `text`

```cpp
/** The whole text. O(n) for the letters, and the way through all the pieces. */
std::string Rope::text() const {
    std::string out;
    while (static_cast<int>(out.size()) < length()) {
        out += find(static_cast<int>(out.size()))->text();
    }
    return out;
}
```

From [rope.cpp](src/rope.cpp).

### The functions they use

```cpp
/** Hangs two nodes below this joint, and adds up what is there. */
void Node::hang(Node *new_left, Node *new_right) {
    left = new_left;
    right = new_right;
    left->above = right->above = this;
    length = left->length + right->length;
    pieces = left->pieces + right->pieces;
}
```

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
/** The piece with the letter at a place; the end of the text belongs to the last piece. */
Node *Rope::find(int place) const {
    Node *node = top_node;
    while (node->left != nullptr) {
        if (place < node->left->length) {
            node = node->left;
        } else {
            place -= node->left->length;
            node = node->right;
        }
    }
    return node;
}
```

```cpp
/** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
static int letters_before(const Node *piece) {
    int letters = 0;
    for (const Node *node = piece; node->above != nullptr; node = node->above) {
        if (node == node->above->right) {
            letters += node->above->left->length;
        }
    }
    return letters;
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
| [rope.cpp](src/rope.cpp) | The edits of a rope, written with loops. |
| [rope.hpp](src/rope.hpp) | A long text in many pieces, joined by a tree. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_rope.cpp](tests/test_rope.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **02-rope-v1** | with loops, for one type of element (this project) |
| [02-rope-v2](../02-rope-v2) | recursively, for one type of element |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
