# Ternary Search Tree in Java

**A spell-checker's word list: each node has one letter and three ways on, so there are no empty places.**

![Ternary Search Tree](docs/images/structure.svg)

A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.

A trie node has room for all 26 letters, and most of that room is empty. Here a node has one letter and three ways on: left for a smaller letter in the same place, right for a larger one, and the middle for the next letter of the word. It works for any letters, and the words stay in order.

The left and right ways make small search trees, so they have the weakness of search trees: words that arrive in order make them long, and words in a mixed order keep them low.

Written recursively. A call goes one node further, so there are at most as many as the letters of the word, and the letters tried in each place.

## The example

A spell-checker's word list, using less memory. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A word list that must be small | a spell-checker needs a list of all words, and a trie finds any of them in a few steps |
| One letter, three ways on | here a node has one letter; when it fits, go on in the middle: t>h>e>n* |
| Is it a word? | contains(this) = true after comparing 6 letters: t, h, e, i, n, s |
| What could it have been? | someone could not read a letter: th?n fits than, then, thin |
| A word taken out | without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*) |
| Good days and bad days | 1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared |

- **[The story, step by step](docs/ternary-search-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. |
| `contains` | Is this a whole word of the tree? Average O(length + log n). |
| `remove` | Takes a word out, and the nodes that no other word needs. Average O(length + log n). |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared
1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared
contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)
best O(1), when the first letter is already missing
space: 4,110 nodes, as many as a trie, but with 3 ways on in each instead of 26
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. @return false if it was there */
public boolean insert(String word) {
    if (word.isEmpty() || word.indexOf(ANY) >= 0) {
        throw new IllegalArgumentException("a word needs at least one letter, and no " + ANY);
    }
    int before = size;
    root = insert(root, word, 0);
    return size > before;
}
```

From [RecursiveTernarySearchTree.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTree.java).

### `contains`

```java
/** Is this a whole word of the tree? Average O(length + log n). */
public boolean contains(String word) {
    Node node = word.isEmpty() ? null : last(root, word, 0);
    return node != null && node.word;
}
```

From [RecursiveTernarySearchTree.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTree.java).

### `remove`

```java
/** Takes a word out, and the nodes that no other word needs. Average O(length + log n). @return false if it was not there */
public boolean remove(String word) {
    if (!contains(word)) {
        return false;
    }
    size--;
    root = remove(root, word, 0);
    return true;
}
```

From [RecursiveTernarySearchTree.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTree.java).

### The functions they use

```java
/** The node of the last letter of a text that is not empty, or null. */
private Node last(Node node, String text, int i) {
    steps.enter();
    Node last = null;
    if (node != null) {
        steps.compare();
        int way = text.charAt(i) - node.letter;
        if (way != 0) {
            last = last(way < 0 ? node.left : node.right, text, i);
        } else {
            last = i + 1 == text.length() ? node : last(node.middle, text, i + 1);
        }
    }
    steps.exit();
    return last;
}
```

```java
/** The words that start with some letters, in order, separated by commas. */
public String startingWith(String start) {
    StringBuilder out = new StringBuilder();
    if (start.isEmpty()) {
        walk(root, new StringBuilder(), null, out);
        return out.toString();
    }
    Node node = last(root, start, 0);
    if (node != null) {
        if (node.word) {
            out.append(start);
        }
        walk(node.middle, new StringBuilder(start), null, out);
    }
    return out.toString();
}
```

```java
/** The words that fit a pattern in which {@link #ANY} stands for any one letter, in order, separated by commas. */
public String matching(String pattern) {
    StringBuilder out = new StringBuilder();
    if (!pattern.isEmpty()) {
        walk(root, new StringBuilder(), pattern, out);
    }
    return out.toString();
}
```

```java
/** Adds the words from a node on that fit the pattern; without a pattern, all of them. */
private void walk(Node node, StringBuilder text, String pattern, StringBuilder out) {
    steps.enter();
    if (node != null) {
        int i = text.length();
        char wanted = pattern == null ? ANY : pattern.charAt(i);
        boolean last = pattern != null && i + 1 == pattern.length();
        if (wanted == ANY || wanted < node.letter) {
            walk(node.left, text, pattern, out);
        }
        if (wanted == ANY || wanted == node.letter) {
            text.append(node.letter);
            if (node.word && (pattern == null || last)) {
                out.append(out.length() > 0 ? ", " : "").append(text);
            }
            if (!last) {
                walk(node.middle, text, pattern, out);
            }
            text.setLength(i);
        }
        if (wanted == ANY || wanted > node.letter) {
            walk(node.right, text, pattern, out);
        }
    }
    steps.exit();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/Node.java) | A node of the tree: one letter, and three ways on. |
| [RecursiveTernarySearchTree.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTree.java) | A ternary search tree: a trie in which the letters that can follow are kept in a small search tree. |
| [RecursiveTernarySearchTreeDemo.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTreeDemo.java) | Follows a spell-checker: is it a word, and if not, what could it have been? |
| [StepCounter.java](src/main/java/com/jk/explore/ternarysearchtreerecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/ternarysearchtreerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveTernarySearchTreeTest.java](src/test/java/com/jk/explore/ternarysearchtreerecursive/RecursiveTernarySearchTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [11-ternary-search-tree-v1](../11-ternary-search-tree-v1) | with loops, for one type of element |
| **11-ternary-search-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Radix Tree](../../trees/10-radix-tree-v1) · Next: [Segment Tree](../../trees/12-segment-tree-v1) · [All projects](../../index.md)
