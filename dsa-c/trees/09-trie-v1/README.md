# Trie in C

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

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

- **[The story, step by step](docs/trie-v1-explained.md)**, with a picture for each step and what the demo prints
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
    for (; *text != '\0' && node != NULL; text++) {
        node = is_letter(*text) ? node->below[*text - 'a'] : NULL;
    }
    return node;
}
```

```c
Status suggest(const Trie *trie, const char *start, int most, VisitFn visit, void *context) {
    const struct node *node = follow(&trie->root, start);
    if (node == NULL || most <= 0) {
        return STATUS_OK;
    }
    size_t length = strlen(start);
    char *text = malloc((size_t) trie->longest + 1);        /* no way down is longer than the longest word */
    const struct node **path = malloc(((size_t) trie->longest - length + 1) * sizeof *path);
    if (text == NULL || path == NULL) {
        free(text);
        free(path);
        return STATUS_NO_MEMORY;
    }
    memcpy(text, start, length + 1);
    /* The way down is kept in path and in text. When a node has no more letters to offer, the walk goes back up
       by one, and carries on after the letter it came from. */
    int depth = 0, letter = 0;
    path[0] = node;
    if (node->word) {
        visit(text, context);
        most--;
    }
    while (most > 0) {
        while (letter < LETTERS && path[depth]->below[letter] == NULL) {
            letter++;
        }
        if (letter < LETTERS) {
            path[depth + 1] = path[depth]->below[letter];
            depth++;
            text[length++] = (char) ('a' + letter);
            text[length] = '\0';
            if (path[depth]->word) {
                visit(text, context);
                most--;
            }
            letter = 0;
        } else if (depth == 0) {
            break;
        } else {
            letter = text[--length] - 'a' + 1;
            depth--;
        }
    }
    free(path);
    free(text);
    return STATUS_OK;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.c](src/demo.c) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [trie.c](src/trie.c) | The trie's operations, written with loops. |
| [trie.h](src/trie.h) | A trie: a tree of letters, in which a word is the way down from the top. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_trie.c](tests/test_trie.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **09-trie-v1** | with loops, for one type of element (this project) |
| [09-trie-v2](../09-trie-v2) | recursively, for one type of element |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
