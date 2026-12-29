# Stack in C

**Undo in a text editor: the last edit made is the first one taken back, so edits are kept on a pile.**

![Stack](docs/images/structure.svg)

A stack of any type on a fixed array: elements are added and removed at one end only, the top.

The elements sit in arr[0] to arr[top], and top is the index of the last one pushed, so an empty stack has top == -1. Push and pop move top by one and touch one place, however many elements there are. The last element in is the first out (LIFO).

Any type is held through void *: the stack stores the address of each element, and the caller keeps the elements themselves. The compiler cannot check that every address is of the same type.

## The example

A text editor's undo, and a browser's back button. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| An editor that undoes the wrong thing | edits so far: type ( at 0, type a at 1, bold at 1, type ] at 2 |
| Keeping the edits on a stack | an empty stack: top = -1, capacity 5 |
| Undo, and undo again | pop gives type ] at 2: top is now 2 |
| Changing your mind: redo | each undone edit was pushed on a second stack: [type ] at 2, bold at 1 <- top] |
| Nothing left to undo, and no room for more | pop on an empty stack: underflow |
| Are the brackets in the document right? | (a[1] + b) balanced: true |
| One stack, any type | the editor pushed addresses of Edit structs; the bracket checker pushed addresses of chars |
| Good days and bad days | push, pop and peek: 1 step in the best, average and worst case |

- **[The story, step by step](docs/stack-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `balanced` | 1 if every bracket in text is closed by the right kind, in the right order, otherwise 0. O(n). |
| `push` | Push: moves top up one place and stores the element there. O(1) in every case. |
| `pop` | Pop: takes the top element and moves top down one place. O(1) in every case. |
| `peek` | Peek: the top element, left where it is. O(1) in every case. |
| `search` | Search from the top down. Best case O(1), at the top; average and worst case O(n). |
| `display` | Display: every element from the bottom to the top. O(n). |

The demo measures it, and prints:

```text
push, pop and peek: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 looks; a stack is not made for searching
space: one array of the capacity, O(n), whether the stack is full or empty
```

## The operations in code

### `balanced`

```c
int balanced(const char *text) {
    Stack open;                     /* holds the address of each opening bracket in text */
    if (!create(&open, (int) strlen(text) + 1)) {
        return 0;
    }
    int ok = 1;
    for (const char *p = text; ok && *p != '\0'; p++) {
        if (*p == '(' || *p == '[' || *p == '{') {
            push(&open, p);
        } else if (*p == ')' || *p == ']' || *p == '}') {
            const void *opened;
            ok = pop(&open, &opened) == STATUS_OK && pair(*(const char *) opened, *p);
        }
    }
    ok = ok && is_empty(&open);     /* anything still open was never closed */
    destroy(&open);
    return ok;
}
```

From [brackets.c](src/brackets.c).

### `push`

```c
/** Push: moves top up one place and stores the element there. O(1) in every case. */
Status push(Stack *s, const void *value) {
    if (is_full(s)) {
        return STATUS_OVERFLOW;
    }
    s->top++;
    s->arr[s->top] = value;
    return STATUS_OK;
}
```

From [stack.c](src/stack.c).

### `pop`

```c
/** Pop: takes the top element and moves top down one place. O(1) in every case. */
Status pop(Stack *s, const void **value) {
    if (is_empty(s)) {
        return STATUS_UNDERFLOW;
    }
    *value = s->arr[s->top];
    s->top--;
    return STATUS_OK;
}
```

From [stack.c](src/stack.c).

### `peek`

```c
/** Peek: the top element, left where it is. O(1) in every case. */
Status peek(const Stack *s, const void **value) {
    if (is_empty(s)) {
        return STATUS_UNDERFLOW;
    }
    *value = s->arr[s->top];
    return STATUS_OK;
}
```

From [stack.c](src/stack.c).

### `search`

```c
/** Search from the top down. Best case O(1), at the top; average and worst case O(n). */
int search(const Stack *s, const void *key, EqualFn equal) {
    for (int i = s->top; i >= 0; i--) {
        if (equal(s->arr[i], key)) {
            return s->top - i;
        }
    }
    return -1;
}
```

From [stack.c](src/stack.c).

### `display`

```c
/** Display: every element from the bottom to the top. O(n). */
void display(const Stack *s, PrintFn print) {
    printf("[");
    for (int i = 0; i <= s->top; i++) {
        printf("%s", i > 0 ? ", " : "");
        print(s->arr[i]);
    }
    printf(is_empty(s) ? "]" : " <- top]");
}
```

From [stack.c](src/stack.c).

### The functions they use

```c
/** Push every opening bracket; every closing bracket must match the one on top, which is popped. */
#include "brackets.h"

#include <string.h>

#include "stack.h"

static int pair(char open, char close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}
```

```c
/** The stack's operations. Only display and search look below the top. */
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

int create(Stack *s, int capacity) {
    s->arr = malloc((size_t) capacity * sizeof *s->arr);
    s->capacity = capacity;
    s->top = -1;
    return s->arr != NULL;
}
```

## The files

| File | What is in it |
| --- | --- |
| [brackets.c](src/brackets.c) | Push every opening bracket; every closing bracket must match the one on top, which is popped. |
| [brackets.h](src/brackets.h) | Checks that brackets are balanced, with a stack. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows one document in a text editor: typing, undoing, redoing, and checking its brackets. |
| [stack.c](src/stack.c) | The stack's operations. |
| [stack.h](src/stack.h) | A stack of any type on a fixed array: elements are added and removed at one end only, the top. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_stack.c](tests/test_stack.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-stack-v1](../01-stack-v1) | with loops, for one type of element |
| **01-stack-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Skip List](../../linked-lists/04-skip-list-v1) · Next: [Queue](../../stacks-and-queues/02-queue-v1) · [All projects](../../index.md)
