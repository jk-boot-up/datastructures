# Radix Tree in Java

**Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on.**

![Radix Tree](docs/images/structure.svg)

A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on.

In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two only when a new word leaves its piece in the middle, and two nodes become one again when the word that made them part is gone. So there are never twice as many nodes as words, however long the words are.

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

- **[The story, step by step](docs/radix-tree-v1-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `insert`

```java
/** Adds a word. O(length of the word). @return false if it was there already */
public boolean insert(String word) {
    if (word.isEmpty()) {
        throw new IllegalArgumentException("a word needs at least one letter");
    }
    longest = word.length() > longest ? word.length() : longest;
    Node node = root;
    String rest = word;
    while (!rest.isEmpty()) {
        Node below = node.belowFor(rest.charAt(0));
        if (below == null) {                // no word goes on like this: the rest is one new piece
            below = new Node(rest, false);
            node.addBelow(below);
            nodes++;
        }
        int shared = shared(below.piece, rest);
        if (shared < below.piece.length()) {
            below.split(shared);
            nodes++;
        }
        node = below;
        rest = rest.substring(shared);
    }
    if (node.word) {
        return false;
    }
    node.word = true;
    size++;
    return true;
}
```

From [RadixTree.java](src/main/java/com/jk/explore/radixtree/RadixTree.java).

### `contains`

```java
/** Is this a whole word of the tree? O(length of the word). */
public boolean contains(String word) {
    Node node = root;
    String rest = word;
    while (!rest.isEmpty()) {
        node = node.belowFor(rest.charAt(0));
        if (node == null) {
            return false;
        }
        steps.visit();
        if (!rest.startsWith(node.piece)) {
            return false;
        }
        rest = rest.substring(node.piece.length());
    }
    return node.word;
}
```

From [RadixTree.java](src/main/java/com/jk/explore/radixtree/RadixTree.java).

### `remove`

```java
/** Takes a word out, and joins the pieces that no longer branch. O(length of the word). @return false if it was not there */
public boolean remove(String word) {
    if (word.isEmpty() || !contains(word)) {
        return false;
    }
    size--;
    Node above = root;
    Node node = root;
    Node aboveThat = root;
    for (int i = 0; i < word.length(); i += node.piece.length()) {
        aboveThat = above;
        above = node;
        node = node.belowFor(word.charAt(i));
    }
    node.word = false;
    tidy(above, node);
    if (above != root) {
        tidy(aboveThat, above);             // it may have lost one of its two ways on
    }
    return true;
}
```

From [RadixTree.java](src/main/java/com/jk/explore/radixtree/RadixTree.java).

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
    Node[] path = new Node[longest + 2];    // the nodes above, to come back to
    int depth = 0;
    int found = 0;
    while (found < most) {
        if (node.word) {
            out.append(found++ > 0 ? ", " : "").append(text);
        }
        if (node.below != null) {
            path[depth++] = node;
            node = node.below;
        } else {
            while (depth > 0 && node.next == null) {        // back up to where something is left to do
                text.setLength(text.length() - node.piece.length());
                node = path[--depth];
            }
            if (depth == 0) {
                break;
            }
            text.setLength(text.length() - node.piece.length());
            node = node.next;
        }
        text.append(node.piece);
    }
    return out.toString();
}
```

```java
/** Takes away a node that is not a word and has nothing below it, or joins it with a single node below it. */
private void tidy(Node above, Node node) {
    if (node.word) {
        return;
    }
    if (node.below == null) {
        above.removeBelow(node);
        nodes--;
    } else if (node.below.next == null) {
        node.join();
        nodes--;
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/radixtree/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/radixtree/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/radixtree/Node.java) | A node of the tree: a piece of a word, and the first of the nodes below it. |
| [RadixTree.java](src/main/java/com/jk/explore/radixtree/RadixTree.java) | A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on. |
| [RadixTreeDemo.java](src/main/java/com/jk/explore/radixtree/RadixTreeDemo.java) | Follows the phone keyboard again, when its words are long and share long beginnings. |
| [StepCounter.java](src/main/java/com/jk/explore/radixtree/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/radixtree/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RadixTreeTest.java](src/test/java/com/jk/explore/radixtree/RadixTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **10-radix-tree-v1** | with loops, for one type of element (this project) |
| [10-radix-tree-v2](../10-radix-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Trie](../../trees/09-trie-v1) · Next: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · [All projects](../../index.md)
