# Ternary Search Tree in C

**A spell-checker's word list: each node has one letter and three ways on, so there are no empty places.**

![Ternary Search Tree](docs/images/structure.svg)

A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.

A trie node has room for all 26 letters, and most of that room is empty. Here a node has one letter and three ways on: left for a smaller letter in the same place, right for a larger one, and the middle for the next letter of the word. It works for any letters, and the words stay in order.

The left and right ways make small search trees, so they have the weakness of search trees: words that arrive in order make them long, and words in a mixed order keep them low.

Written recursively. A call goes one node further, so there are at most as many as the letters of the word, and the letters tried in each place.

The tree keeps the letters itself, so the caller's words may go away after insert.

## The example

A spell-checker's word list, using less memory. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A word list that must be small | a spell-checker needs a list of all words, and a trie finds any of them in a few steps |
| One letter, three ways on | here a node has one letter; when it fits, go on in the middle: t>h>e>n* |
| Is it a word? | contains this: yes, after comparing 6 letters: t, h, e, i, n, s |
| What could it have been? | someone could not read a letter: th?n fits than, then, thin |
| A word taken out | without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*) |
| Good days and bad days | 1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared |

- **[The story, step by step](docs/ternary-search-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. |
| `contains` | Is this a whole word of the tree? Average O(length + log n). |
| `delete_word` | Takes a word out, and the nodes that no other word needs. Average O(length + log n). |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared
1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared
contains, insert and delete: O(length + log n) on average; at worst O(length x letters in one place)
best O(1), when the first letter is already missing
space: 4110 nodes, as many as a trie, but of 32 bytes each instead of 216
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```c
/** Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. */
Status insert(TernarySearchTree *tree, const char *word) {
    if (*word == '\0' || strchr(word, ANY) != NULL) {
        return STATUS_BAD_WORD;
    }
    int length = (int) strlen(word);
    tree->longest = length > tree->longest ? length : tree->longest;
    Status status = insert_rest(&tree->root, word);
    tree->size += status == STATUS_OK;
    return status;
}
```

From [ternary_search_tree.c](src/ternary_search_tree.c).

### `contains`

```c
/** Is this a whole word of the tree? Average O(length + log n). */
int contains(const TernarySearchTree *tree, const char *word) {
    const struct node *node = *word == '\0' ? NULL : last(tree->root, word);
    return node != NULL && node->word;
}
```

From [ternary_search_tree.c](src/ternary_search_tree.c).

### `delete_word`

```c
/** Takes a word out, and the nodes that no other word needs. Average O(length + log n). */
Status delete_word(TernarySearchTree *tree, const char *word) {
    if (!contains(tree, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&tree->root, word);
    tree->size--;
    return STATUS_OK;
}
```

From [ternary_search_tree.c](src/ternary_search_tree.c).

### The functions they use

```c
/** Recursive in every version: it goes no deeper than the longest search. */
static void free_part(struct node *node) {
    if (node != NULL) {
        free_part(node->left);
        free_part(node->middle);
        free_part(node->right);
        free(node);
    }
}
```

```c
/** Adds the rest of a word. When memory runs out, a few letters may be left over; they do no harm. */
static Status insert_rest(struct node **place, const char *word) {
    if (*place == NULL && (*place = new_node(*word)) == NULL) {
        return STATUS_NO_MEMORY;
    }
    struct node *node = *place;
    if (*word < node->letter) {
        return insert_rest(&node->left, word);
    }
    if (*word > node->letter) {
        return insert_rest(&node->right, word);
    }
    if (word[1] != '\0') {
        return insert_rest(&node->middle, word + 1);
    }
    Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;     /* base case: the last letter has its node */
    node->word = 1;
    return status;
}
```

```c
/** The node of the last letter of a text that is not empty, or NULL. */
static const struct node *last(const struct node *node, const char *text) {
    if (node == NULL) {
        return NULL;
    }
    if (*text != node->letter) {
        return last(*text < node->letter ? node->left : node->right, text);
    }
    return text[1] == '\0' ? node : last(node->middle, text + 1);
}
```

```c
/** Shows the words from a node on that fit the pattern; without a pattern, all of them. text holds the i letters before. */
static Status walk(const struct node *node, char *text, size_t i, const char *pattern, VisitFn visit, void *context) {
    if (node == NULL) {
        return STATUS_OK;
    }
    char wanted = pattern == NULL ? ANY : pattern[i];
    int is_last = pattern != NULL && pattern[i + 1] == '\0';
    if (wanted == ANY || wanted < node->letter) {
        walk(node->left, text, i, pattern, visit, context);
    }
    if (wanted == ANY || wanted == node->letter) {
        text[i] = node->letter;
        if (node->word && (pattern == NULL || is_last)) {
            text[i + 1] = '\0';
            visit(text, context);
        }
        if (!is_last) {
            walk(node->middle, text, i + 1, pattern, visit, context);
        }
    }
    if (wanted == ANY || wanted > node->letter) {
        walk(node->right, text, i, pattern, visit, context);
    }
    return STATUS_OK;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a spell-checker: is it a word, and if not, what could it have been? |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [ternary_search_tree.c](src/ternary_search_tree.c) | The ternary search tree's operations, written recursively. |
| [ternary_search_tree.h](src/ternary_search_tree.h) | A ternary search tree: a trie in which the letters that can follow are kept in a small search tree. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_ternary_search_tree.c](tests/test_ternary_search_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [11-ternary-search-tree-v1](../11-ternary-search-tree-v1) | with loops, for one type of element |
| **11-ternary-search-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Radix Tree](../../trees/10-radix-tree-v1) · Next: [Segment Tree](../../trees/12-segment-tree-v1) · [All projects](../../index.md)
