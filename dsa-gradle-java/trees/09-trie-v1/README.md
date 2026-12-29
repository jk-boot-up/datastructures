# Trie in Java

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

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

- **[The story, step by step](docs/trie-v1-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `insert`

```java
/** Adds a word. O(length of the word). @return false if it was there already */
public boolean insert(String word) {
    check(word);
    longest = word.length() > longest ? word.length() : longest;
    Node node = root;
    for (int i = 0; i < word.length(); i++) {
        steps.look();
        int letter = word.charAt(i) - 'a';
        if (node.below[letter] == null) {
            node.below[letter] = new Node();
            nodes++;
        }
        node = node.below[letter];
    }
    if (node.word) {
        return false;
    }
    node.word = true;
    size++;
    return true;
}
```

From [Trie.java](src/main/java/com/jk/explore/trie/Trie.java).

### `contains`

```java
/** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
public boolean contains(String word) {
    Node node = follow(word);
    return node != null && node.word;
}
```

From [Trie.java](src/main/java/com/jk/explore/trie/Trie.java).

### `remove`

```java
/** Takes a word out, and the nodes that no other word needs. O(length of the word). @return false if it was not there */
public boolean remove(String word) {
    if (!contains(word)) {
        return false;
    }
    size--;
    Node lastNeeded = root;                 // the lowest node on the way that another word needs
    int cut = 0;                            // and the place in the word after which nothing is needed
    Node node = root;
    for (int i = 0; i < word.length(); i++) {
        if (node.word || branches(node)) {
            lastNeeded = node;
            cut = i;
        }
        node = node.below(word.charAt(i));
    }
    node.word = false;
    if (!node.goesOn()) {
        lastNeeded.below[word.charAt(cut) - 'a'] = null;
        nodes -= word.length() - cut;
    }
    return true;
}
```

From [Trie.java](src/main/java/com/jk/explore/trie/Trie.java).

### The functions they use

```java
/** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
public String suggest(String start, int most) {
    StringBuilder out = new StringBuilder();
    Node node = follow(start);
    if (node == null || most <= 0) {
        return "";
    }
    // The way down is kept in path and in text. When a node has no more letters to offer, the walk
    // goes back up by one, and carries on after the letter it came from.
    Node[] path = new Node[longest - start.length() + 1];
    StringBuilder text = new StringBuilder(start);
    int found = 0;
    int depth = 0;
    int letter = 0;
    path[0] = node;
    if (node.word) {
        out.append(text);
        found++;
    }
    while (found < most) {
        while (letter < LETTERS && path[depth].below[letter] == null) {
            letter++;
        }
        if (letter < LETTERS) {
            path[depth + 1] = path[depth].below[letter];
            depth++;
            text.append((char) ('a' + letter));
            if (path[depth].word) {
                out.append(found++ > 0 ? ", " : "").append(text);
            }
            letter = 0;
        } else if (depth == 0) {
            break;
        } else {
            letter = text.charAt(text.length() - 1) - 'a' + 1;
            text.setLength(text.length() - 1);
            depth--;
        }
    }
    return out.toString();
}
```

```java
/** The node at the end of some letters, or null. */
private Node follow(String text) {
    Node node = root;
    for (int i = 0; i < text.length() && node != null; i++) {
        steps.look();
        node = isLetter(text.charAt(i)) ? node.below(text.charAt(i)) : null;
    }
    return node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/trie/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/trie/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/trie/Node.java) | A node of the trie: one way down for each letter, and whether a word ends here. |
| [StepCounter.java](src/main/java/com/jk/explore/trie/StepCounter.java) | Counts what a trie operation costs, so the demo prints real numbers instead of claims. |
| [Trie.java](src/main/java/com/jk/explore/trie/Trie.java) | A trie: a tree of letters, in which a word is the way down from the top. |
| [TrieDemo.java](src/main/java/com/jk/explore/trie/TrieDemo.java) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/trie/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [TrieTest.java](src/test/java/com/jk/explore/trie/TrieTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **09-trie-v1** | with loops, for one type of element (this project) |
| [09-trie-v2](../09-trie-v2) | recursively, for one type of element |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
