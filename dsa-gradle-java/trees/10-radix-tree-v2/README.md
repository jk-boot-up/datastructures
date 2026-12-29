# Radix Tree in Java

**Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on.**

![Radix Tree](docs/images/structure.svg)

A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on.

In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two only when a new word leaves its piece in the middle, and two nodes become one again when the word that made them part is gone. So there are never twice as many nodes as words, however long the words are.

Written recursively: a word is a piece, and then the rest of the word below it. There are at most as many calls as the word has letters, so they cannot overflow the call stack.

## The example

The same suggestions, with shared beginnings stored once. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Lonely letters | a trie keeps a phone's words as a tree with one letter in each node |
| A whole piece in one node | so keep the letters together until something branches off: (interview*) |
| Is it a word? | contains(internet) = true, through 3 nodes: inter, n, et |
| What the phone suggests | i, n, t, e, r, v: interval, interview |
| A word taken out | without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*)) |
| Good days and bad days | among 1,000 words of six letters, finding one goes through 3 nodes instead of 6 |

- **[The story, step by step](docs/radix-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. O(length of the word). |
| `contains` | Is this a whole word of the tree? O(length of the word). |
| `remove` | Takes a word out, and joins the pieces that no longer branch. O(length of the word). |

The demo measures it, and prints:

```text
contains, insert and remove: O(length of the word), since all its letters are still compared
best O(1), when no word starts with its first letter
space: 1,111 nodes, where a trie needs 4,111
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Adds a word. O(length of the word). @return false if it was there already */
public boolean insert(String word) {
    if (word.isEmpty()) {
        throw new IllegalArgumentException("a word needs at least one letter");
    }
    longest = word.length() > longest ? word.length() : longest;
    int before = size;
    insert(root, word);
    return size > before;
}
```

From [RecursiveRadixTree.java](src/main/java/com/jk/explore/radixtreerecursive/RecursiveRadixTree.java).

### `contains`

```java
/** Is this a whole word of the tree? O(length of the word). */
public boolean contains(String word) {
    return contains(root, word);
}
```

From [RecursiveRadixTree.java](src/main/java/com/jk/explore/radixtreerecursive/RecursiveRadixTree.java).

### `remove`

```java
/** Takes a word out, and joins the pieces that no longer branch. O(length of the word). @return false if it was not there */
public boolean remove(String word) {
    if (word.isEmpty() || !contains(word)) {
        return false;
    }
    size--;
    remove(root, word);
    return true;
}
```

From [RecursiveRadixTree.java](src/main/java/com/jk/explore/radixtreerecursive/RecursiveRadixTree.java).

### The functions they use

```java
/** The node below whose piece begins with a letter, or null. */
Node belowFor(char letter) {
    Node node = below;
    while (node != null && node.piece.charAt(0) < letter) {
        node = node.next;
    }
    return node != null && node.piece.charAt(0) == letter ? node : null;
}
```

```java
/** Cuts the piece in two: the letters from place {@code at} on move to a new node below. */
void split(int at) {
    Node rest = new Node(piece.substring(at), word);
    rest.below = below;
    piece = piece.substring(0, at);
    word = false;
    below = rest;
}
```

```java
/** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
public String suggest(String start, int most) {
    Node node = root;
    String rest = start;
    StringBuilder text = new StringBuilder();       // the pieces on the way to the node
    while (!rest.isEmpty()) {
        node = node.belowFor(rest.charAt(0));
        if (node == null || !rest.startsWith(node.piece) && !node.piece.startsWith(rest)) {
            return "";
        }
        text.append(node.piece);
        rest = rest.length() > node.piece.length() ? rest.substring(node.piece.length()) : "";
    }
    StringBuilder out = new StringBuilder();
    suggest(node, text, most, out);
    return out.toString();
}
```

```java
/** Adds the words from a node on. @return how many may still follow */
private int suggest(Node node, StringBuilder text, int most, StringBuilder out) {
    steps.enter();
    int left = most;
    if (node.word && left > 0) {
        out.append(out.length() > 0 ? ", " : "").append(text);
        left--;
    }
    for (Node below = node.below; below != null && left > 0; below = below.next) {
        text.append(below.piece);
        left = suggest(below, text, left, out);
        text.setLength(text.length() - below.piece.length());
    }
    steps.exit();
    return left;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/radixtreerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/radixtreerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/radixtreerecursive/Node.java) | A node of the tree: a piece of a word, and the first of the nodes below it. |
| [RecursiveRadixTree.java](src/main/java/com/jk/explore/radixtreerecursive/RecursiveRadixTree.java) | A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on. |
| [RecursiveRadixTreeDemo.java](src/main/java/com/jk/explore/radixtreerecursive/RecursiveRadixTreeDemo.java) | Follows the phone keyboard again, when its words are long and share long beginnings. |
| [StepCounter.java](src/main/java/com/jk/explore/radixtreerecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/radixtreerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveRadixTreeTest.java](src/test/java/com/jk/explore/radixtreerecursive/RecursiveRadixTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [10-radix-tree-v1](../10-radix-tree-v1) | with loops, for one type of element |
| **10-radix-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Trie](../../trees/09-trie-v1) · Next: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · [All projects](../../index.md)
