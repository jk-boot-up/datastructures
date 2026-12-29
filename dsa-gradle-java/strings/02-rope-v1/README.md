# Rope in Java

**A long text in many pieces: an edit changes a few nodes and never moves a letter.**

![Rope](docs/images/structure.svg)

A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.

Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.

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

- **[The story, step by step](docs/rope-v1-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `charAt`

```java
/** One letter of the text. O(log p) for p pieces. */
public char charAt(int place) {
    if (place < 0 || place >= length()) {
        throw new IndexOutOfBoundsException("place " + place + " of " + length());
    }
    Node piece = find(place);
    return piece.source.charAt(piece.start + place - lettersBefore(piece));
}
```

From [Rope.java](src/main/java/com/jk/explore/rope/Rope.java).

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
    if (top == null) {
        top = piece;
        return;
    }
    Node old = find(place);
    Node above = old.above;
    int inside = place - lettersBefore(old);
    Node joint;
    if (inside == 0) {
        joint = new Node(piece, old);
    } else if (inside == old.length) {
        joint = new Node(old, piece);
    } else {
        Node rest = old.cut(inside);
        joint = new Node(new Node(old, piece), rest);
    }
    replace(above, old, joint);
    settle(above);
}
```

From [Rope.java](src/main/java/com/jk/explore/rope/Rope.java).

### `delete`

```java
/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
public void delete(int from, int to) {
    if (from < 0 || to < from || to > length()) {
        throw new IndexOutOfBoundsException("places " + from + " to " + to + " of " + length());
    }
    while (from < to) {                                     // one piece after another
        Node piece = find(from);
        Node above = piece.above;
        int inside = from - lettersBefore(piece);
        int gone = Math.min(to - from, piece.length - inside);
        if (gone == piece.length) {
            remove(piece);
        } else if (inside > 0 && inside + gone < piece.length) {
            Node rest = piece.cut(inside + gone);           // from the middle: a piece on each side is left
            piece.length = inside;
            replace(above, piece, new Node(piece, rest));
            settle(above);
        } else {
            piece.start += inside == 0 ? gone : 0;          // from an end: the window gets smaller
            piece.length -= gone;
            settle(above);
        }
        to -= gone;
    }
}
```

From [Rope.java](src/main/java/com/jk/explore/rope/Rope.java).

### `text`

```java
/** The whole text. O(n) for the letters, and the way through all the pieces. */
public String text() {
    StringBuilder out = new StringBuilder();
    while (out.length() < length()) {
        Node piece = find(out.length());
        out.append(piece.source, piece.start, piece.start + piece.length);
    }
    return out.toString();
}
```

From [Rope.java](src/main/java/com/jk/explore/rope/Rope.java).

### The functions they use

```java
/** Hangs two nodes below this joint, and adds up what is there. */
void hang(Node left, Node right) {
    this.left = left;
    this.right = right;
    left.above = this;
    right.above = this;
    length = left.length + right.length;
    pieces = left.pieces + right.pieces;
}
```

```java
/** The piece with the letter at a place; the end of the text belongs to the last piece. */
private Node find(int place) {
    Node node = top;
    while (!node.isPiece()) {
        steps.step();
        if (place < node.left.length) {
            node = node.left;
        } else {
            place -= node.left.length;
            node = node.right;
        }
    }
    return node;
}
```

```java
/** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
private static int lettersBefore(Node piece) {
    int letters = 0;
    for (Node node = piece; node.above != null; node = node.above) {
        if (node == node.above.right) {
            letters += node.above.left.length;
        }
    }
    return letters;
}
```

```java
/** Takes a whole piece out. The joint above it is not needed any more, and its other side takes its place. */
private void remove(Node piece) {
    Node joint = piece.above;
    if (joint == null) {
        top = null;
        return;
    }
    Node above = joint.above;
    replace(above, joint, joint.left == piece ? joint.right : joint.left);
    settle(above);
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/rope/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/rope/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/rope/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/rope/Node.java) | A node of the rope: at the bottom a piece of the text, and above that a joint with two nodes below it. |
| [Rope.java](src/main/java/com/jk/explore/rope/Rope.java) | A long text in many pieces, joined by a tree. |
| [RopeDemo.java](src/main/java/com/jk/explore/rope/RopeDemo.java) | Follows a writer who changes a sentence, and then a whole novel. |
| [StepCounter.java](src/main/java/com/jk/explore/rope/StepCounter.java) | Counts what an edit costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/rope/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RopeTest.java](src/test/java/com/jk/explore/rope/RopeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **02-rope-v1** | with loops, for one type of element (this project) |
| [02-rope-v2](../02-rope-v2) | recursively, for one type of element |

---

Strings and text. Before this: [Gap Buffer](../../strings/01-gap-buffer) · Next: [Suffix Array](../../strings/03-suffix-array) · [All projects](../../index.md)
