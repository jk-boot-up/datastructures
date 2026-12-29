# Stack in C++

**Undo in a text editor: the last edit made is the first one taken back, so edits are kept on a pile.**

![Stack](docs/images/structure.svg)

A stack of any type on a fixed array: elements are added and removed at one end only, the top.

The elements sit in arr[0] to arr[top], and top is the index of the last one pushed, so an empty stack has top == -1. Push and pop move top by one and touch one place, however many elements there are. The last element in is the first out (LIFO).

## The example

A text editor's undo, and a browser's back button. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| An editor that undoes the wrong thing | edits so far: type ( at 0, type a at 1, bold at 1, type ] at 2 |
| Keeping the edits on a stack | an empty stack: top = -1, capacity 5 |
| Undo, and undo again | pop() = type ] at 2: top is now 2 |
| Changing your mind: redo | each undone edit was pushed on a second stack: [type ] at 2, bold at 1 <- top] |
| Nothing left to undo, and no room for more | pop() on an empty stack: underflow: the stack is empty |
| Are the brackets in the document right? | (a[1] + b) balanced: true |
| One stack, any type | the editor used Stack&lt;Edit>; the bracket checker used Stack&lt;char> |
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
| `balanced` | True if every bracket in text is closed by the right kind, in the right order. O(n). |
| `push` | Push: moves top up one place and stores the element there. O(1) in every case. |
| `pop` | Pop: takes the top element and moves top down one place. O(1) in every case. |
| `peek` | Peek: the top element, left where it is. O(1) in every case. |
| `search` | Search: how far below the top the nearest match is, or -1. Best O(1), average and worst O(n). |
| `display` | Display: every element from the bottom to the top. O(n). |

The demo measures it, and prints:

```text
push, pop and peek: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 looks; a stack is not made for searching
space: one array of the capacity, O(n), whether the stack is full or empty
```

## The operations in code

### `balanced`

```cpp
bool balanced(const std::string &text) {
    Stack<char> open(static_cast<int>(text.size()) + 1);
    for (char ch : text) {
        if (ch == '(' || ch == '[' || ch == '{') {
            open.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (open.is_empty() || !pair(open.pop(), ch)) {
                return false;               /* nothing open, or closed by the wrong kind */
            }
        }
    }
    return open.is_empty();                 /* anything still open was never closed */
}
```

From [brackets.cpp](src/brackets.cpp).

### `push`

```cpp
/** Push: moves top up one place and stores the element there. O(1) in every case. */
void push(const T &value) {
    if (is_full()) {
        throw std::overflow_error("overflow: the stack is full");
    }
    top++;
    arr[top] = value;
}
```

From [stack.hpp](src/stack.hpp).

### `pop`

```cpp
/** Pop: takes the top element and moves top down one place. O(1) in every case. */
T pop() {
    if (is_empty()) {
        throw std::underflow_error("underflow: the stack is empty");
    }
    T value = arr[top];
    top--;
    return value;
}
```

From [stack.hpp](src/stack.hpp).

### `peek`

```cpp
/** Peek: the top element, left where it is. O(1) in every case. */
const T &peek() const {
    if (is_empty()) {
        throw std::underflow_error("underflow: the stack is empty");
    }
    return arr[top];
}
```

From [stack.hpp](src/stack.hpp).

### `search`

```cpp
/** Search: how far below the top the nearest match is, or -1. Best O(1), average and worst O(n). */
int search(const T &key) const {
    for (int i = top; i >= 0; i--) {
        if (arr[i] == key) {
            return top - i;
        }
    }
    return -1;
}
```

From [stack.hpp](src/stack.hpp).

### `display`

```cpp
/** Display: every element from the bottom to the top. O(n). */
void display(std::ostream &out) const {
    out << '[';
    for (int i = 0; i <= top; i++) {
        out << (i > 0 ? ", " : "") << arr[i];
    }
    out << (is_empty() ? "]" : " <- top]");
}
```

From [stack.hpp](src/stack.hpp).

### The functions they use

```cpp
/** Push every opening bracket; every closing bracket must match the one on top, which is popped. */
#include "brackets.hpp"

#include "stack.hpp"

static bool pair(char open, char close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}
```

## The files

| File | What is in it |
| --- | --- |
| [brackets.cpp](src/brackets.cpp) | Push every opening bracket; every closing bracket must match the one on top, which is popped. |
| [brackets.hpp](src/brackets.hpp) | Checks that brackets are balanced, with a stack. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows one document in a text editor: typing, undoing, redoing, and checking its brackets. |
| [stack.hpp](src/stack.hpp) | A stack of any type on a fixed array: elements are added and removed at one end only, the top. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_stack.cpp](tests/test_stack.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-stack-v1](../01-stack-v1) | with loops, for one type of element |
| **01-stack-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Skip List](../../linked-lists/04-skip-list-v1) · Next: [Queue](../../stacks-and-queues/02-queue-v1) · [All projects](../../index.md)
