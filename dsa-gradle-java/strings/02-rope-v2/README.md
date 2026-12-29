# Rope in Java

**A long text in many pieces: an edit changes a few nodes and never moves a letter.**

![Rope](docs/images/structure.svg)

A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.

Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.

The operations are written recursively: each call does the work at one node and leaves the rest to the next.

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

- **[The story, step by step](docs/rope-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `charAt` | One letter of the text. O(log p) for p pieces. |
| `insert` | Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. |
| `delete` | Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. |
| `text` | The whole text. O(n) for the letters, and the way through all the pieces. |

The demo measures it, and prints:

```text
letters all over the novel are found after: best 9, average 11.4, worst 15 steps
charAt: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)
insert: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew
space: O(n + p), the letters that were typed, and two nodes for each piece
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `charAt`

```java
/** One letter of the text. O(log p) for p pieces. */
public char charAt(int place) {
    if (place < 0 || place >= length()) {
        throw new IndexOutOfBoundsException("place " + place + " of " + length());
    }
    return charAt(top, place);
}
```

From [RecursiveRope.java](src/main/java/com/jk/explore/roperecursive/RecursiveRope.java).

### `insert`

```java
/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. */
public void insert(int place, String text) {
    if (place < 0 || place > length()) {
        throw new IndexOutOfBoundsException("place " + place + " of " + length());
    }
    if (text.isEmpty()) {
        return;
    }
    Node piece = new Node(text, 0, text.length());
    top = insert(top, place, piece);
}
```

From [RecursiveRope.java](src/main/java/com/jk/explore/roperecursive/RecursiveRope.java).

### `delete`

```java
/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
public void delete(int from, int to) {
    if (from < 0 || to < from || to > length()) {
        throw new IndexOutOfBoundsException("places " + from + " to " + to + " of " + length());
    }
    if (top != null) {
        top = delete(top, from, to);
    }
}
```

From [RecursiveRope.java](src/main/java/com/jk/explore/roperecursive/RecursiveRope.java).

### `text`

```java
/** The whole text. O(n) for the letters, and the way through all the pieces. */
public String text() {
    StringBuilder out = new StringBuilder();
    write(top, out);
    return out.toString();
}
```

From [RecursiveRope.java](src/main/java/com/jk/explore/roperecursive/RecursiveRope.java).

### The functions they use

```java
/** @return what stands in the place of the node now */
private Node insert(Node node, int place, Node piece) {
    if (node == null) {
        return piece;
    }
    if (node.isPiece()) {
        if (place == 0) {
            return new Node(piece, node);
        }
        if (place == node.length) {
            return new Node(node, piece);
        }
        Node rest = node.cut(place);
        return new Node(new Node(node, piece), rest);
    }
    steps.step();
    if (place < node.left.length) {
        node.hang(insert(node.left, place, piece), node.right);
    } else {
        node.hang(node.left, insert(node.right, place - node.left.length, piece));
    }
    return settled(node);
}
```

```java
/** The places are counted from the first letter of the node. @return what is left of the node, or null */
private Node delete(Node node, int from, int to) {
    if (from >= node.length || to <= 0 || from == to) {
        return node;
    }
    if (from <= 0 && to >= node.length) {
        return null;
    }
    if (node.isPiece()) {
        if (from <= 0) {
            return node.cut(to);
        }
        Node rest = to < node.length ? node.cut(to) : null;
        node.length = from;
        return rest == null ? node : new Node(node, rest);
    }
    steps.step();
    int before = node.left.length;
    Node left = delete(node.left, from, to);
    Node right = delete(node.right, from - before, to - before);
    if (left == null || right == null) {
        return left == null ? right : left;
    }
    node.hang(left, right);
    return settled(node);
}
```

```java
/** Hangs the pieces below a joint anew when it leans to one side. */
private static Node settled(Node node) {
    if (!node.leans()) {
        return node;
    }
    Node[] pieces = new Node[node.pieces];
    Node[] joints = new Node[node.pieces];
    gather(node, pieces, joints, 0);
    return hangInHalves(pieces, joints, 0, pieces.length);
}
```

```java
/** Writes down all pieces from left to right, and the joint behind each of them. @return how many pieces there are so far */
private static int gather(Node node, Node[] pieces, Node[] joints, int n) {
    if (node.isPiece()) {
        pieces[n] = node;
        return n + 1;
    }
    n = gather(node.left, pieces, joints, n);
    joints[n - 1] = node;
    return gather(node.right, pieces, joints, n);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/roperecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/roperecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/roperecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/roperecursive/Node.java) | A node of the rope: at the bottom a piece of the text, and above that a joint with two nodes below it. |
| [RecursiveRope.java](src/main/java/com/jk/explore/roperecursive/RecursiveRope.java) | A long text in many pieces, joined by a tree. |
| [RecursiveRopeDemo.java](src/main/java/com/jk/explore/roperecursive/RecursiveRopeDemo.java) | Follows a writer who changes a sentence, and then a whole novel. |
| [StepCounter.java](src/main/java/com/jk/explore/roperecursive/StepCounter.java) | Counts what an edit costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/roperecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveRopeTest.java](src/test/java/com/jk/explore/roperecursive/RecursiveRopeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-rope-v1](../02-rope-v1) | with loops, for one type of element |
| **02-rope-v2** | recursively, for one type of element (this project) |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
