# Gap Buffer in C++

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
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `type` | Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. |
| `delete_before` | Deletes the letter before the cursor: the gap gets one place larger. O(1). |
| `delete_after` | Deletes the letter after the cursor. O(1). |
| `move_to` | Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. |
| `at` | One letter of the text, wherever the cursor is. O(1). |
| `text` | The whole text without the gap. O(n). |

The demo measures it, and prints:

```text
1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves
1,000 letters, each typed at quite another place: best 12, average 3608.2, worst 10515 moves
type: O(1) on average, O(n) when the gap is full; delete_before, delete_after and at: O(1)
move_to: best O(1), average and worst O(n), but a cursor mostly stays close to where it was
space: O(n), the text and the gap, and never more than twice the longest text so far
```

## The operations in code

### `type`

```cpp
/** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
void GapBuffer::type(char letter) {
    if (gap_start == gap_end) {
        grow();
    }
    letters[gap_start++] = letter;
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

### `delete_before`

```cpp
/** Deletes the letter before the cursor: the gap gets one place larger. O(1). */
bool GapBuffer::delete_before() {
    if (gap_start == 0) {
        return false;
    }
    gap_start--;
    return true;
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

### `delete_after`

```cpp
/** Deletes the letter after the cursor. O(1). */
bool GapBuffer::delete_after() {
    if (gap_end == room) {
        return false;
    }
    gap_end++;
    return true;
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

### `move_to`

```cpp
/** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
void GapBuffer::move_to(int place) {
    if (place < 0 || place > length()) {
        throw std::out_of_range("no such place in the text");
    }
    while (gap_start > place) {
        letters[--gap_end] = letters[--gap_start];
    }
    while (gap_start < place) {
        letters[gap_start++] = letters[gap_end++];
    }
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

### `at`

```cpp
/** One letter of the text, wherever the cursor is. O(1). */
char GapBuffer::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    return letters[place < gap_start ? place : place + gap_end - gap_start];
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

### `text`

```cpp
/** The whole text without the gap. O(n). */
std::string GapBuffer::text() const {
    return std::string(letters, letters + gap_start) + std::string(letters + gap_end, letters + room);
}
```

From [gap_buffer.cpp](src/gap_buffer.cpp).

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows somebody who types a letter in a text editor, and then changes it. |
| [gap_buffer.cpp](src/gap_buffer.cpp) | The edits of a gap buffer. |
| [gap_buffer.hpp](src/gap_buffer.hpp) | A text that is being typed: one array of letters, with a gap of free places at the cursor. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_gap_buffer.cpp](tests/test_gap_buffer.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · Next: [Rope](../../strings/02-rope-v1) · [All projects](../../index.md)
