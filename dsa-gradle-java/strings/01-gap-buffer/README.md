# Gap Buffer in Java

**A text editor keeps its free places at the cursor, so typing moves nothing.**

![Gap Buffer](docs/images/structure.svg)

A text that is being typed: one array of letters, with a gap of free places at the cursor.

A new letter goes into the gap, so nothing has to make room for it. When the cursor moves, the letters it passes jump over the gap to the other side. When the gap is full, the array is doubled.

## The example

Typing in a text editor. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Typing in the middle of a text | a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on |
| A gap at the cursor | the trick: keep the free places where the cursor is, shown as dots here |
| The cursor moves | an n is missing, so the cursor goes one place back, and the comma jumps over the gap: 1 move |
| Deleting makes the gap larger | the cursor goes behind the first word: 4 moves |
| The gap is full | five more letters, but only 2 free places: the array is doubled, and 12 letters are copied once |
| Good days and bad days | a text of 10,000 letters: a jump to the middle takes 5,000 moves, once |

- **[The story, step by step](docs/gap-buffer-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `type` | Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. |
| `deleteBefore` | Deletes the letter before the cursor: the gap gets one place larger. O(1). |
| `deleteAfter` | Deletes the letter after the cursor. O(1). |
| `moveTo` | Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. |
| `charAt` | One letter of the text, wherever the cursor is. O(1). |
| `text` | The whole text without the gap. O(n). |

The demo measures it, and prints:

```text
1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves
1,000 letters, each typed at quite another place: best 12, average 3,608.2, worst 10,515 moves
type: O(1) on average, O(n) when the gap is full; deleteBefore, deleteAfter and charAt: O(1)
moveTo: best O(1), average and worst O(n), but a cursor mostly stays close to where it was
space: O(n), the text and the gap, and never more than twice the longest text so far
```

## The operations in code

### `type`

```java
/** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
public void type(char letter) {
    if (gapStart == gapEnd) {
        grow();
    }
    letters[gapStart++] = letter;
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

### `deleteBefore`

```java
/** Deletes the letter before the cursor: the gap gets one place larger. O(1). @return false at the beginning */
public boolean deleteBefore() {
    if (gapStart == 0) {
        return false;
    }
    gapStart--;
    return true;
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

### `deleteAfter`

```java
/** Deletes the letter after the cursor. O(1). @return false at the end */
public boolean deleteAfter() {
    if (gapEnd == letters.length) {
        return false;
    }
    gapEnd++;
    return true;
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

### `moveTo`

```java
/** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
public void moveTo(int place) {
    if (place < 0 || place > length()) {
        throw new IndexOutOfBoundsException("place " + place + " of " + length());
    }
    while (gapStart > place) {
        letters[--gapEnd] = letters[--gapStart];
        steps.move();
    }
    while (gapStart < place) {
        letters[gapStart++] = letters[gapEnd++];
        steps.move();
    }
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

### `charAt`

```java
/** One letter of the text, wherever the cursor is. O(1). */
public char charAt(int place) {
    if (place < 0 || place >= length()) {
        throw new IndexOutOfBoundsException("place " + place + " of " + length());
    }
    return letters[place < gapStart ? place : place + gapEnd - gapStart];
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

### `text`

```java
/** The whole text without the gap. O(n). */
public String text() {
    return new String(letters, 0, gapStart) + new String(letters, gapEnd, letters.length - gapEnd);
}
```

From [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java).

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/gapbuffer/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GapBuffer.java](src/main/java/com/jk/explore/gapbuffer/GapBuffer.java) | A text that is being typed: one array of letters, with a gap of free places at the cursor. |
| [GapBufferDemo.java](src/main/java/com/jk/explore/gapbuffer/GapBufferDemo.java) | Follows somebody who types a letter in a text editor, and then changes it. |
| [Lines.java](src/main/java/com/jk/explore/gapbuffer/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/gapbuffer/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/gapbuffer/StepCounter.java) | Counts what an edit costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/gapbuffer/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GapBufferTest.java](src/test/java/com/jk/explore/gapbuffer/GapBufferTest.java) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · Next: [Rope](../../strings/02-rope-v1) · [All projects](../../index.md)
