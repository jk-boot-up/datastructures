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

## The operations in code

### `letter_at`

```c
/** One letter of the text. O(log p) for p pieces. */
char letter_at(const Rope *rope, int place) {
    if (place < 0 || place >= length(rope)) {
        return '\0';
    }
    const struct node *piece = find(rope, place);
    return piece->letters[place - letters_before(piece)];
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
    if (rope->top == NULL) {
        rope->top = piece;
        return STATUS_OK;
    }
    struct node *old = find(rope, place), *above = old->above, *joint;
    int inside = place - letters_before(old);
    if (inside == 0) {
        joint = new_joint(rope, piece, old);
    } else if (inside == old->length) {
        joint = new_joint(rope, old, piece);
    } else {
        struct node *rest = cut(rope, old, inside);
        joint = new_joint(rope, new_joint(rope, old, piece), rest);
    }
    replace(rope, above, old, joint);
    settle(above);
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
    while (from < to) {                             /* one piece after another */
        struct node *piece = find(rope, from), *above = piece->above;
        int inside = from - letters_before(piece);
        int gone = to - from < piece->length - inside ? to - from : piece->length - inside;
        if (gone == piece->length) {
            remove_piece(rope, piece);
        } else if (inside > 0 && inside + gone < piece->length) {
            struct node *rest = cut(rope, piece, inside + gone);        /* from the middle: a piece on each side is left */
            piece->length = inside;
            replace(rope, above, piece, new_joint(rope, piece, rest));
            settle(above);
        } else {
            piece->letters += inside == 0 ? gone : 0;                   /* from an end: the window gets smaller */
            piece->length -= gone;
            settle(above);
        }
        to -= gone;
    }
    return STATUS_OK;
}
```

From [rope.c](src/rope.c).

### `copy_text`

```c
/** The whole text. O(n) for the letters, and the way through all the pieces. */
void copy_text(const Rope *rope, char *text) {
    int n = 0;
    while (n < length(rope)) {
        const struct node *piece = find(rope, n);
        memcpy(text + n, piece->letters, (size_t) piece->length);
        n += piece->length;
    }
    text[n] = '\0';
}
```

From [rope.c](src/rope.c).

### The functions they use

```c
/** Hangs two nodes below a joint, and adds up what is there. */
static void hang(struct node *joint, struct node *left, struct node *right) {
    joint->left = left;
    joint->right = right;
    left->above = right->above = joint;
    joint->length = left->length + right->length;
    joint->pieces = left->pieces + right->pieces;
}
```

```c
/** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
static int letters_before(const struct node *piece) {
    int letters = 0;
    for (const struct node *node = piece; node->above != NULL; node = node->above) {
        if (node == node->above->right) {
            letters += node->above->left->length;
        }
    }
    return letters;
}
```

```c
/** Hangs the pieces below a joint anew, in halves. Without memory for that, they are left as they are. */
static void hang_anew(struct node *node) {
    int n = node->pieces, found = 0, joined = 0, count = 0, used = 1;
    struct node **pieces = malloc(3 * (size_t) n * sizeof *pieces), **joints = pieces + n, **waiting = joints + n;
    int *first = malloc((size_t) n * sizeof *first);
    if (pieces == NULL || first == NULL) {
        free(pieces);
        free(first);
        return;
    }
    waiting[count++] = node;
    while (count > 0) {                             /* write down all pieces from left to right */
        struct node *next = waiting[--count];
        if (is_piece(next)) {
            pieces[found++] = next;
        } else {
            joints[joined++] = next;
            waiting[count++] = next->right;
            waiting[count++] = next->left;
        }
    }
    first[0] = 0;                                   /* each joint gets a row of pieces, and shares it out in halves */
    for (int i = 0; i < used; i++) {
        int half = joints[i]->pieces / 2, rest = joints[i]->pieces - half, middle = first[i] + half;
        joints[i]->left = half == 1 ? pieces[first[i]] : joints[used];
        if (half > 1) {
            first[used] = first[i];
            joints[used++]->pieces = half;
        }
        joints[i]->right = rest == 1 ? pieces[middle] : joints[used];
        if (rest > 1) {
            first[used] = middle;
            joints[used++]->pieces = rest;
        }
    }
    for (int i = used - 1; i >= 0; i--) {           /* from the bottom to the top */
        hang(joints[i], joints[i]->left, joints[i]->right);
    }
    free(pieces);
    free(first);
}
```

```c
/** Adds up anew on the way to the top, and hangs the pieces anew below the highest joint that leans to one side. */
static void settle(struct node *node) {
    struct node *leaning = NULL;
    for (; node != NULL; node = node->above) {
        hang(node, node->left, node->right);
        if (leans(node)) {
            leaning = node;
        }
    }
    if (leaning != NULL) {
        hang_anew(leaning);
    }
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
| [rope.c](src/rope.c) | The edits of a rope, written with loops. |
| [rope.h](src/rope.h) | A long text in many pieces, joined by a tree. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_rope.c](tests/test_rope.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **02-rope-v1** | with loops, for one type of element (this project) |
| [02-rope-v2](../02-rope-v2) | recursively, for one type of element |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
