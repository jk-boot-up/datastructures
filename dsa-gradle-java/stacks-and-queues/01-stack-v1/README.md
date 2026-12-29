# Stack in Java

**Undo in a text editor: the last edit made is the first one taken back, so edits are kept on a pile.**

![Stack](docs/images/structure.svg)

A stack of strings on a fixed array: elements are added and removed at one end only, the top.

Written the way a C textbook writes it: the elements sit in `arr[0]` to `arr[top]`, and `top` is the index of the last one pushed, so an empty stack has `top == -1`. Push and pop move `top` by one and touch one place, however many elements there are. The last element in is the first out (LIFO).

## The example

A text editor's undo, and a browser's back button. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| An editor that undoes the wrong thing | edits so far: type (, type a, bold, type ] |
| Keeping the edits on a stack | an empty stack: top = -1, capacity 5 |
| Undo, and undo again | pop() = type ]: 1 step, top is now 2 |
| Changing your mind: redo | each undone edit was pushed on a second stack: [type ], bold <- top] |
| Nothing left to undo, and no room for more | pop() on an empty stack: underflow: the stack is empty |
| Are the brackets in the document right? | (a[1] + b) balanced: true |
| Good days and bad days | with up to 1,000 edits on the stack |

- **[The story, step by step](docs/stack-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `balanced` | True if every bracket in `text` is closed by the right kind, in the right order. O(n). |
| `size` | The number of elements. O(1). |
| `push` | Push: moves top up one place and stores the element there. O(1) in every case. |
| `pop` | Pop: takes the top element and moves top down one place. O(1) in every case. |
| `peek` | Peek: the top element, left where it is. O(1) in every case. |
| `search` | Search: how far below the top the nearest element equal to `key` is (0 for the top itself), or -1. Best case O(1), at the top; average and worst case O(n). |
| `display` | Display: every element from the bottom to the top. O(n). |

The demo measures it, and prints:

```text
push: best 1, average 1.0, worst 1 step
pop: best 1, average 1.0, worst 1 step
search: best 1, average 500.5, worst 1,000 steps; a stack is not made for searching
space: one array of the capacity, O(n), whether the stack is full or empty
```

## The operations in code

### `balanced`

```java
/** True if every bracket in {@code text} is closed by the right kind, in the right order. O(n). */
public static boolean balanced(String text) {
    Stack open = new Stack(text.length() + 1);
    for (int i = 0; i < text.length(); i++) {
        char ch = text.charAt(i);
        if (ch == '(' || ch == '[' || ch == '{') {
            open.push(String.valueOf(ch));
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (open.isEmpty()) {
                return false;                   // a closing bracket with nothing open
            }
            char opened = open.pop().charAt(0);
            if (!pair(opened, ch)) {
                return false;                   // closed by the wrong kind
            }
        }
    }
    return open.isEmpty();                      // anything still open was never closed
}
```

From [Brackets.java](src/main/java/com/jk/explore/stack/Brackets.java).

### `size`

```java
/** The number of elements. O(1). */
public int size() {
    return top + 1;
}
```

From [Stack.java](src/main/java/com/jk/explore/stack/Stack.java).

### `push`

```java
/**
 * Push: moves top up one place and stores the element there. O(1) in every case.
 *
 * @throws IllegalStateException "overflow" when the stack is full
 */
public void push(String value) {
    if (isFull()) {
        throw new IllegalStateException("overflow: the stack is full (" + size() + " of " + arr.length + ")");
    }
    top++;
    arr[top] = value;
    steps.step();
}
```

From [Stack.java](src/main/java/com/jk/explore/stack/Stack.java).

### `pop`

```java
/**
 * Pop: takes the top element and moves top down one place. O(1) in every case.
 *
 * @throws IllegalStateException "underflow" when the stack is empty
 */
public String pop() {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the stack is empty");
    }
    String value = arr[top];
    arr[top] = null;            // so the garbage collector can free the element
    top--;
    steps.step();
    return value;
}
```

From [Stack.java](src/main/java/com/jk/explore/stack/Stack.java).

### `peek`

```java
/** Peek: the top element, left where it is. O(1) in every case. */
public String peek() {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the stack is empty");
    }
    steps.step();
    return arr[top];
}
```

From [Stack.java](src/main/java/com/jk/explore/stack/Stack.java).

### `search`

```java
/**
 * Search: how far below the top the nearest element equal to {@code key} is (0 for the top
 * itself), or -1. Best case O(1), at the top; average and worst case O(n).
 */
public int search(String key) {
    for (int i = top; i >= 0; i--) {
        steps.step();
        if (arr[i].equals(key)) {
            return top - i;
        }
    }
    return -1;
}
```

From [Stack.java](src/main/java/com/jk/explore/stack/Stack.java).

### The functions they use

```java
/**
 * An empty stack with room for {@code capacity} elements.
 *
 * @throws IllegalArgumentException if {@code capacity} is less than 1
 */
public Stack(int capacity) {
    if (capacity < 1) {
        throw new IllegalArgumentException("capacity must be at least 1: " + capacity);
    }
    this.arr = new String[capacity];
}
```

```java
/** The same text as {@link #display()}, without counting steps. */
@Override
public String toString() {
    StringBuilder s = new StringBuilder("[");
    for (int i = 0; i <= top; i++) {
        s.append(i > 0 ? ", " : "").append(arr[i]);
    }
    return s.append(isEmpty() ? "]" : " <- top]").toString();
}
```

## The files

| File | What is in it |
| --- | --- |
| [Brackets.java](src/main/java/com/jk/explore/stack/Brackets.java) | Checks that brackets are balanced, with a stack: push every opening bracket; every closing bracket must match the one on top, which is popped. |
| [Costs.java](src/main/java/com/jk/explore/stack/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/stack/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Stack.java](src/main/java/com/jk/explore/stack/Stack.java) | A stack of strings on a fixed array: elements are added and removed at one end only, the top. |
| [StackDemo.java](src/main/java/com/jk/explore/stack/StackDemo.java) | Follows one document in a text editor: typing, undoing, redoing, and checking its brackets. |
| [StepCounter.java](src/main/java/com/jk/explore/stack/StepCounter.java) | Counts what a stack operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/stack/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [StackTest.java](src/test/java/com/jk/explore/stack/StackTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **01-stack-v1** | with loops, for one type of element (this project) |
| [01-stack-v2](../01-stack-v2) | with loops, for any type of element |

---

Stacks and queues. Before this: [Skip List](../../linked-lists/04-skip-list-v1) · Next: [Queue](../../stacks-and-queues/02-queue-v1) · [All projects](../../index.md)
