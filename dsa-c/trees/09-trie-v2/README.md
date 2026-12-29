# Trie in C

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

Written recursively: a word is its first letter, and then the rest of the word in the node below. The calls go as deep as the word is long, so they cannot overflow the call stack.

The trie keeps the letters itself, so the caller's words may go away after insert.

## The example

A phone keyboard suggesting the rest of a word. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The rest of a word | you type c, a, r, and the phone already offers card, care and cart |
| A tree of letters | car is three steps down, with a star where a word ends: (c(a(r*))) |
| Is it a word? | contains care: yes, after 4 letters |
| What the phone suggests | c, a, r: car, card, care, cart |
| A word taken out | without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*))) |
| Good days and bad days | among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too |

- **[The story, step by step](docs/trie-v2-explained.md)**, with a picture for each step and what the demo prints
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
| `contains` | Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. |
| `delete_word` | Takes a word out, and the nodes that no other word needs. O(length of the word). |

The demo measures it, and prints:

```text
contains, insert and delete: O(length of the word); best O(1), when nothing starts with its first letter
suggestions: O(letters typed), and then the part of the trie that is shown
space: those 1,000 words need 4111 nodes of 216 bytes, and nearly all their places are empty
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```c
/** Adds a word. O(length of the word). */
Status insert(Trie *trie, const char *word) {
    if (!is_word(word)) {
        return STATUS_BAD_WORD;
    }
    Status status = insert_rest(&trie->root, word);
    if (status == STATUS_OK) {
        int length = (int) strlen(word);
        trie->longest = length > trie->longest ? length : trie->longest;
        trie->size++;
    }
    return status;
}
```

From [trie.c](src/trie.c).

### `contains`

```c
/** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
int contains(const Trie *trie, const char *word) {
    const struct node *node = follow(&trie->root, word);
    return node != NULL && node->word;
}
```

From [trie.c](src/trie.c).

### `delete_word`

```c
/** Takes a word out, and the nodes that no other word needs. O(length of the word). */
Status delete_word(Trie *trie, const char *word) {
    if (!contains(trie, word)) {
        return STATUS_NOT_FOUND;
    }
    delete_rest(&trie->root, word);
    trie->size--;
    return STATUS_OK;
}
```

From [trie.c](src/trie.c).

### The functions they use

```c
/** Frees all nodes below one. Recursive in every version: it goes only as deep as the longest word. */
static void free_below(struct node *node) {
    for (int i = 0; i < LETTERS; i++) {
        if (node->below[i] != NULL) {
            free_below(node->below[i]);
            free(node->below[i]);
            node->below[i] = NULL;
        }
    }
}
```

```c
/** The node at the end of some letters, or NULL. */
static const struct node *follow(const struct node *node, const char *text) {
    if (node == NULL || *text == '\0') {        /* base case: all letters are used up, or no word goes on */
        return node;
    }
    return is_letter(*text) ? follow(node->below[*text - 'a'], text + 1) : NULL;
}
```

```c
/** Adds the rest of a word below a node. */
static Status insert_rest(struct node *node, const char *word) {
    if (*word == '\0') {
        Status status = node->word ? STATUS_ALREADY_IN : STATUS_OK;
        node->word = 1;
        return status;
    }
    struct node **below = &node->below[*word - 'a'];
    int is_new = *below == NULL;
    if (is_new) {
        *below = calloc(1, sizeof(struct node));
        if (*below == NULL) {
            return STATUS_NO_MEMORY;
        }
    }
    Status status = insert_rest(*below, word + 1);
    if (is_new && status == STATUS_NO_MEMORY) {
        free(*below);
        *below = NULL;
    }
    return status;
}
```

```c
/** Shows the words from a node on. text holds the letters on the way to the node. Returns how many may still follow. */
static int suggest_from(const struct node *node, char *text, size_t length, int most, VisitFn visit, void *context) {
    if (node->word && most > 0) {
        text[length] = '\0';
        visit(text, context);
        most--;
    }
    for (int i = 0; i < LETTERS && most > 0; i++) {
        if (node->below[i] != NULL) {
            text[length] = (char) ('a' + i);
            most = suggest_from(node->below[i], text, length + 1, most, visit, context);
        }
    }
    return most;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.c](src/demo.c) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [trie.c](src/trie.c) | The trie's operations, written recursively. |
| [trie.h](src/trie.h) | A trie: a tree of letters, in which a word is the way down from the top. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_trie.c](tests/test_trie.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [09-trie-v1](../09-trie-v1) | with loops, for one type of element |
| **09-trie-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
