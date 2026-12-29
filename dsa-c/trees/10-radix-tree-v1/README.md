# Radix Tree in C

**Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on.**

![Radix Tree](docs/images/structure.svg)

A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on.

In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two only when a new word leaves its piece in the middle, and two nodes become one again when the word that made them part is gone. So there are never twice as many nodes as words, however long the words are.

The tree keeps the letters itself, so the caller's words may go away after insert.

## The example

The same suggestions, with shared beginnings stored once. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Lonely letters | a trie keeps a phone's words as a tree with one letter in each node |
| A whole piece in one node | so keep the letters together until something branches off: (interview*) |
| Is it a word? | contains internet: yes, through 3 nodes: inter, n, et |
| What the phone suggests | i, n, t, e, r, v: interval, interview |
| A word taken out | without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*)) |
| Good days and bad days | among 1,000 words of six letters, finding one goes through 3 nodes instead of 6 |

- **[The story, step by step](docs/radix-tree-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. O(length of the word). |
| `contains` | Is this a whole word of the tree? O(length of the word). |
| `delete_word` | Takes a word out, and joins the pieces that no longer branch. O(length of the word). |

The demo measures it, and prints:

```text
contains, insert and delete: O(length of the word), since all its letters are still compared
best O(1), when no word starts with its first letter
space: 1111 nodes, where a trie needs 4111
```

## The operations in code

### `insert`

```c
/** Adds a word. O(length of the word). */
Status insert(RadixTree *tree, const char *word) {
    if (*word == '\0') {
        return STATUS_BAD_WORD;
    }
    Status status = insert_rest(&tree->root, word);
    if (status == STATUS_OK) {
        int length = (int) strlen(word);
        tree->longest = length > tree->longest ? length : tree->longest;
        tree->size++;
    }
    return status;
}
```

From [radix_tree.c](src/radix_tree.c).

### `contains`

```c
/** Is this a whole word of the tree? O(length of the word). */
int contains(const RadixTree *tree, const char *word) {
    return contains_rest(&tree->root, word);
}
```

From [radix_tree.c](src/radix_tree.c).

### `delete_word`

```c
/** Takes a word out, and joins the pieces that no longer branch. O(length of the word). */
Status delete_word(RadixTree *tree, const char *word) {
    if (*word == '\0' || !contains(tree, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&tree->root, word);
    tree->size--;
    return STATUS_OK;
}
```

From [radix_tree.c](src/radix_tree.c).

### The functions they use

```c
/** Frees everything below a node. Recursive in every version: it goes no deeper than the longest word. */
static void free_below(struct node *node) {
    while (node->below != NULL) {
        struct node *gone = node->below;
        node->below = gone->next;
        free_below(gone);
        free_node(gone);
    }
}
```

```c
/** Takes away a node that is not a word and has nothing below it, or joins it with a single node below it. */
static void tidy(struct node **place) {
    struct node *node = *place, *below = node->below;
    if (node->word) {
        return;
    }
    if (below == NULL) {
        *place = node->next;
        free_node(node);
    } else if (below->next == NULL) {
        char *piece = realloc(node->piece, strlen(node->piece) + strlen(below->piece) + 1);
        if (piece == NULL) {
            return;                             /* two nodes instead of one: longer than need be, but right */
        }
        node->piece = strcat(piece, below->piece);
        node->word = below->word;
        node->below = below->below;
        free_node(below);
    }
}
```

```c
/** Shows the words from a node on. text holds the pieces on the way to the node, and path has room for the nodes. */
static void suggest_from(const struct node *node, char *text, const struct node **path, int most, VisitFn visit, void *context) {
    int depth = 0;
    size_t length = strlen(text);
    while (most > 0) {
        if (node->word) {
            visit(text, context);
            most--;
        }
        if (node->below != NULL) {
            path[depth++] = node;               /* to come back to */
            node = node->below;
        } else {
            while (depth > 0 && node->next == NULL) {       /* back up to where something is left to do */
                length -= strlen(node->piece);
                node = path[--depth];
            }
            if (depth == 0) {
                return;
            }
            length -= strlen(node->piece);
            node = node->next;
        }
        strcpy(text + length, node->piece);
        length += strlen(node->piece);
    }
}
```

```c
Status suggest(const RadixTree *tree, const char *start, int most, VisitFn visit, void *context) {
    char *text = calloc((size_t) tree->longest + 1, 1);     /* the pieces on the way: never longer than the longest word */
    const struct node **path = malloc(((size_t) tree->longest + 1) * sizeof *path);
    if (text == NULL || path == NULL) {
        free(text);
        free(path);
        return STATUS_NO_MEMORY;
    }
    const struct node *node = &tree->root;
    while (*start != '\0' && node != NULL) {
        node = below_for(node, *start);
        if (node != NULL) {
            size_t n = shared(node->piece, start);
            if (start[n] != '\0' && node->piece[n] != '\0') {
                node = NULL;                    /* neither is the beginning of the other */
            } else {
                strcat(text, node->piece);
                start += n;
            }
        }
    }
    if (node != NULL) {
        suggest_from(node, text, path, most, visit, context);
    }
    free(path);
    free(text);
    return STATUS_OK;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.c](src/demo.c) | Follows the phone keyboard again, when its words are long and share long beginnings. |
| [radix_tree.c](src/radix_tree.c) | The radix tree's operations, written with loops. |
| [radix_tree.h](src/radix_tree.h) | A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_radix_tree.c](tests/test_radix_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **10-radix-tree-v1** | with loops, for one type of element (this project) |
| [10-radix-tree-v2](../10-radix-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Trie](../../trees/09-trie-v1) · Next: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · [All projects](../../index.md)
