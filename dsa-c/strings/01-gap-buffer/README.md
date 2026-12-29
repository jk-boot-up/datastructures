# Gap Buffer in C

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
| `type_letter` | Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. |
| `delete_before` | Deletes the letter before the cursor: the gap gets one place larger. O(1). |
| `delete_after` | Deletes the letter after the cursor. O(1). |
| `move_to` | Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. |
| `letter_at` | One letter of the text, wherever the cursor is. O(1). |
| `copy_text` | The whole text without the gap. O(n). |

The demo measures it, and prints:

```text
1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves
1,000 letters, each typed at quite another place: best 12, average 3608.2, worst 10515 moves
type_letter: O(1) on average, O(n) when the gap is full; delete_before, delete_after and letter_at: O(1)
move_to: best O(1), average and worst O(n), but a cursor mostly stays close to where it was
space: O(n), the text and the gap, and never more than twice the longest text so far
```

## The operations in code

### `type_letter`

```c
/** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
Status type_letter(GapBuffer *page, char letter) {
    if (page->gap_start == page->gap_end && grow(page) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    page->letters[page->gap_start++] = letter;
    return STATUS_OK;
}
```

From [gap_buffer.c](src/gap_buffer.c).

### `delete_before`

```c
/** Deletes the letter before the cursor: the gap gets one place larger. O(1). */
Status delete_before(GapBuffer *page) {
    if (page->gap_start == 0) {
        return STATUS_NO_SUCH_PLACE;
    }
    page->gap_start--;
    return STATUS_OK;
}
```

From [gap_buffer.c](src/gap_buffer.c).

### `delete_after`

```c
/** Deletes the letter after the cursor. O(1). */
Status delete_after(GapBuffer *page) {
    if (page->gap_end == page->capacity) {
        return STATUS_NO_SUCH_PLACE;
    }
    page->gap_end++;
    return STATUS_OK;
}
```

From [gap_buffer.c](src/gap_buffer.c).

### `move_to`

```c
/** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
Status move_to(GapBuffer *page, int place) {
    if (place < 0 || place > length(page)) {
        return STATUS_NO_SUCH_PLACE;
    }
    while (page->gap_start > place) {
        page->letters[--page->gap_end] = page->letters[--page->gap_start];
    }
    while (page->gap_start < place) {
        page->letters[page->gap_start++] = page->letters[page->gap_end++];
    }
    return STATUS_OK;
}
```

From [gap_buffer.c](src/gap_buffer.c).

### `letter_at`

```c
/** One letter of the text, wherever the cursor is. O(1). */
char letter_at(const GapBuffer *page, int place) {
    if (place < 0 || place >= length(page)) {
        return '\0';
    }
    return page->letters[place < page->gap_start ? place : place + page->gap_end - page->gap_start];
}
```

From [gap_buffer.c](src/gap_buffer.c).

### `copy_text`

```c
/** The whole text without the gap. O(n). */
void copy_text(const GapBuffer *page, char *text) {
    int n = length(page);
    for (int i = 0; i < n; i++) {
        text[i] = letter_at(page, i);
    }
    text[n] = '\0';
}
```

From [gap_buffer.c](src/gap_buffer.c).

### The functions they use

```c
/** The edits of a gap buffer. */
#include "gap_buffer.h"

#include <stdlib.h>

Status create(GapBuffer *page, int capacity) {
    page->capacity = capacity > 0 ? capacity : 1;
    page->gap_start = 0;
    page->gap_end = page->capacity;
    page->letters = malloc((size_t) page->capacity);
    return page->letters == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows somebody who types a letter in a text editor, and then changes it. |
| [gap_buffer.c](src/gap_buffer.c) | The edits of a gap buffer. |
| [gap_buffer.h](src/gap_buffer.h) | A text that is being typed: one array of letters, with a gap of free places at the cursor. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_gap_buffer.c](tests/test_gap_buffer.c) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Disjoint Set (Union-Find)](../../graphs/04-disjoint-set-v1) · Next: [Rope](../../strings/02-rope-v1) · [All projects](../../index.md)
