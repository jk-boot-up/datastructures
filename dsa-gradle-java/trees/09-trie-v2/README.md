# Trie in Java

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

Written recursively: a word is its first letter, and then the rest of the word in the node below. The calls go as deep as the word is long, so they cannot overflow the call stack.

## The example

A phone keyboard suggesting the rest of a word. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The rest of a word | you type c, a, r, and the phone already offers card, care and cart |
| A tree of letters | car is three steps down, with a star where a word ends: (c(a(r*))) |
| Is it a word? | contains(care) = true after 4 letters |
| What the phone suggests | c, a, r: car, card, care, cart |
| A word taken out | without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*))) |
| Good days and bad days | among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too |

- **[The story, step by step](docs/trie-v2-explained.md)**, with a picture for each step and what the demo prints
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
| `contains` | Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. |
| `remove` | Takes a word out, and the nodes that no other word needs. O(length of the word). |

The demo measures it, and prints:

```text
contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter
suggestions: O(letters typed), and then the part of the trie that is shown
space: those 1,000 words need 4,111 nodes with 26 places each, and nearly all places are empty
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Adds a word. O(length of the word). @return false if it was there already */
public boolean insert(String word) {
    check(word);
    longest = word.length() > longest ? word.length() : longest;
    int before = size;
    insert(root, word, 0);
    return size > before;
}
```

From [RecursiveTrie.java](src/main/java/com/jk/explore/trierecursive/RecursiveTrie.java).

### `contains`

```java
/** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
public boolean contains(String word) {
    Node node = follow(root, word, 0);
    return node != null && node.word;
}
```

From [RecursiveTrie.java](src/main/java/com/jk/explore/trierecursive/RecursiveTrie.java).

### `remove`

```java
/** Takes a word out, and the nodes that no other word needs. O(length of the word). @return false if it was not there */
public boolean remove(String word) {
    if (!contains(word)) {
        return false;
    }
    size--;
    remove(root, word, 0);
    return true;
}
```

From [RecursiveTrie.java](src/main/java/com/jk/explore/trierecursive/RecursiveTrie.java).

### The functions they use

```java
/** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
public String suggest(String start, int most) {
    StringBuilder out = new StringBuilder();
    Node node = follow(root, start, 0);
    if (node != null) {
        suggest(node, new StringBuilder(start), most, out);
    }
    return out.toString();
}
```

```java
/** The node at the end of some letters, or null. The letters before place i have been followed already. */
private Node follow(Node node, String text, int i) {
    steps.enter();
    Node end = node;
    if (node != null && i < text.length()) {
        steps.look();
        end = isLetter(text.charAt(i)) ? follow(node.below(text.charAt(i)), text, i + 1) : null;
    }
    steps.exit();
    return end;
}
```

```java
/** Takes the rest of a word out below a node. @return true if no word needs the node any more */
private boolean remove(Node node, String word, int i) {
    steps.enter();
    if (i == word.length()) {
        node.word = false;
    } else if (remove(node.below(word.charAt(i)), word, i + 1)) {
        node.below[word.charAt(i) - 'a'] = null;
        nodes--;
    }
    boolean useless = !node.word && !node.goesOn();
    steps.exit();
    return useless;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/trierecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/trierecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/trierecursive/Node.java) | A node of the trie: one way down for each letter, and whether a word ends here. |
| [RecursiveTrie.java](src/main/java/com/jk/explore/trierecursive/RecursiveTrie.java) | A trie: a tree of letters, in which a word is the way down from the top. |
| [RecursiveTrieDemo.java](src/main/java/com/jk/explore/trierecursive/RecursiveTrieDemo.java) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [StepCounter.java](src/main/java/com/jk/explore/trierecursive/StepCounter.java) | Counts what a trie operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/trierecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveTrieTest.java](src/test/java/com/jk/explore/trierecursive/RecursiveTrieTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [09-trie-v1](../09-trie-v1) | with loops, for one type of element |
| **09-trie-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
