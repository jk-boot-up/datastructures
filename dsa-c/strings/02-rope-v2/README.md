# Rope in C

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
| `letter_at` | One letter of the text. O(log p) for p pieces. |
| `insert_text` | Puts a text in before the letter at a place, or at the end. Average O(log p), however long the rope is. |
| `delete_text` | Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. |
| `copy_text` | The whole text. O(n) for the letters, and the way through all the pieces. |

The demo measures it, and prints:

```text
letters all over the novel are found after: best 9, average 11.4, worst 15 steps
letter_at: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)
insert_text: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew
space: O(n + p), the letters that were typed, and two nodes for each piece
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `letter_at`

```c
/** One letter of the text. O(log p) for p pieces. */
char letter_at(const Rope *rope, int place) {
    if (place < 0 || place >= length(rope)) {
        return '\0';
    }
    return find_letter(rope->top, place);
}
```

From [rope.c](src/rope.c).

### `insert_text`

```c
/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the rope is. */
Status insert_text(Rope *rope, int place, const char *text) {
    size_t letters = strlen(text);
    if (place < 0 || place > length(rope)) {
        return STATUS_NO_SUCH_PLACE;
    }
    if (letters == 0) {
        return STATUS_OK;
    }
    struct typed *typed = malloc(sizeof *typed + letters + 1);
    if (typed == NULL || keep_ready(rope, 4) != STATUS_OK) {
        free(typed);
        return STATUS_NO_MEMORY;
    }
    memcpy(typed->letters, text, letters + 1);
    typed->next = rope->typed;
    rope->typed = typed;
    struct node *piece = new_piece(rope, typed->letters, (int) letters);
    rope->top = put_in(rope, rope->top, place, piece);
    return STATUS_OK;
}
```

From [rope.c](src/rope.c).

### `delete_text`

```c
/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
Status delete_text(Rope *rope, int from, int to) {
    if (from < 0 || to < from || to > length(rope)) {
        return STATUS_NO_SUCH_PLACE;
    }
    if (keep_ready(rope, 2) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    rope->top = take_out(rope, rope->top, from, to);
    return STATUS_OK;
}
```

From [rope.c](src/rope.c).

### `copy_text`

```c
/** The whole text. O(n) for the letters, and the way through all the pieces. */
void copy_text(const Rope *rope, char *text) {
    *write_letters(rope->top, text) = '\0';
}
```

From [rope.c](src/rope.c).

### The functions they use

```c
/** Hangs two nodes below a joint, and adds up what is there. */
static void hang(struct node *joint, struct node *left, struct node *right) {
    joint->left = left;
    joint->right = right;
    joint->length = left->length + right->length;
    joint->pieces = left->pieces + right->pieces;
}
```

```c
/** Writes down all pieces from left to right, and the joint behind each of them. Returns how many pieces there are so far. */
static int gather(struct node *node, struct node **pieces, struct node **joints, int n) {
    if (is_piece(node)) {
        pieces[n] = node;
        return n + 1;
    }
    n = gather(node->left, pieces, joints, n);
    joints[n - 1] = node;
    return gather(node->right, pieces, joints, n);
}
```

```c
/** Returns the place behind the last letter. */
static char *write_letters(const struct node *node, char *text) {
    if (node == NULL) {
        return text;
    }
    if (is_piece(node)) {
        memcpy(text, node->letters, (size_t) node->length);
        return text + node->length;
    }
    return write_letters(node->right, write_letters(node->left, text));
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a writer who changes a sentence, and then a whole novel. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [rope.c](src/rope.c) | The edits of a rope, written recursively. |
| [rope.h](src/rope.h) | A long text in many pieces, joined by a tree. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_rope.c](tests/test_rope.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-rope-v1](../02-rope-v1) | with loops, for one type of element |
| **02-rope-v2** | recursively, for one type of element (this project) |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
