# Problem statement — implement a generic singly linked list

> **Read this before you read `README.md`.**
> This file states the problem and nothing else: no solution, no code from the
> implementation, no spoilers. Try it first — an hour spent failing here is
> worth ten hours of reading afterwards. When you are ready to compare, the
> worked solution is in [`README.md`](README.md), the running code is in
> `src/main/java/org/jk/dsa/learning/`, and you can watch the operations move
> in [`docs/animation.html`](docs/animation.html).

---

## Table of contents

1. [The statement](#1-the-statement)
2. [The API you must provide](#2-the-api-you-must-provide)
3. [Worked examples](#3-worked-examples)
4. [Constraints and rules](#4-constraints-and-rules)
5. [Required complexity](#5-required-complexity)
6. [What to think about before writing code](#6-what-to-think-about-before-writing-code)
7. [Hints, in increasing order of spoiler](#7-hints-in-increasing-order-of-spoiler)
8. [How to check your answer](#8-how-to-check-your-answer)
9. [Follow-up problems](#9-follow-up-problems)
10. [Common mistakes](#10-common-mistakes)

---

## 1. The statement

Implement a **generic singly linked list** — a class `SinglyLinkedList<T>` that
stores a sequence of elements of any type `T` in a chain of nodes, where each
node holds one element and a single reference to the node after it.

You may **not** use `java.util.LinkedList`, `java.util.ArrayList`, an array, or
any other collection to hold the elements. The elements must live in nodes you
create, linked to each other by a `next` reference and nothing else. Building
the chain *is* the problem; a wrapper around an existing collection answers a
different question.

A node looks like this and may hold nothing more:

```
+-----------+--------+
|   value   |  next  |----> the next node, or null if this is the last one
+-----------+--------+
```

Note what is missing: there is **no reference back to the previous node**, and
there is **no index**. Those two absences are the whole difficulty of this
exercise, and every design decision you make will trace back to one of them.

## 2. The API you must provide

Group by group, with the behaviour each method must have.

**Creating**

| Method | Behaviour |
|---|---|
| `SinglyLinkedList()` | a new, empty list |
| `static of(E... values)` | a list holding the arguments, in that order |
| `static copyOf(Iterable<? extends E>)` | a list holding a copy of any iterable's elements, in order |

**Asking**

| Method | Behaviour |
|---|---|
| `size()` | how many elements are stored |
| `isEmpty()` | whether the list holds nothing |
| `get(int index)` | the element at a zero-based position |
| `set(int index, T value)` | overwrite that position; return the value that was there |
| `first()` / `last()` | the elements at the two ends |
| `indexOf(T)` / `lastIndexOf(T)` | position of the first / last match, or `-1` |
| `contains(T)` | whether the value is present |

**Adding**

| Method | Behaviour |
|---|---|
| `addFirst(T)` | insert at the front |
| `addLast(T)` / `add(T)` | append at the back |
| `insertAt(int index, T)` | insert so the value ends up at `index`; `index == size()` means append |
| `addAll(Iterable<? extends T>)` | append every element, in order; report whether the list changed |

**Removing**

| Method | Behaviour |
|---|---|
| `removeFirst()` / `removeLast()` | remove and return the element at each end |
| `removeAt(int index)` | remove and return the element at a position |
| `remove(T value)` | remove the *first* node holding that value; report whether anything went |
| `removeIf(Predicate<? super T>)` | remove every matching element in a single pass; return how many went |
| `clear()` | empty the list |

**Traversing and converting**

| Method | Behaviour |
|---|---|
| `iterator()` | make the list usable in an enhanced `for` loop, front to back |
| `toList()` / `toArray()` | an independent copy of the elements, in order |
| `toString()` | something readable, e.g. `[A -> B -> C]` and `[]` when empty |
| `equals` / `hashCode` | two lists are equal when they hold equal elements in the same order |

**The classic algorithms** — these are the reason linked lists are an interview
staple, and each one must run in **O(1) extra memory**:

| Method | Behaviour |
|---|---|
| `reverse()` | turn the list around *in place*, without creating new nodes |
| `reversed()` | return a reversed copy, leaving this list untouched |
| `findMiddle()` | the middle element, without using a stored length; for an even length return the *second* of the two middles |
| `nthFromEnd(int n)` | the element `n` places from the end, `n == 1` being the last, in a single pass |
| `hasCycle()` | whether the chain loops back on itself |

## 3. Worked examples

**Building and reading**

```
new SinglyLinkedList<String>()   ->  []            size 0
addLast("C"); addLast("D")       ->  [C -> D]      size 2
addFirst("A")                    ->  [A -> C -> D]
insertAt(1, "B")                 ->  [A -> B -> C -> D]
get(2)                           ->  "C"
indexOf("B")                     ->  1
last()                           ->  "D"
```

**Removing**

```
[A -> B -> C -> D -> E -> F]
removeFirst()   ->  returns "A",  list becomes [B -> C -> D -> E -> F]
removeLast()    ->  returns "F",  list becomes [B -> C -> D -> E]
removeAt(1)     ->  returns "C",  list becomes [B -> D -> E]
remove("D")     ->  returns true, list becomes [B -> E]
remove("nope")  ->  returns false, list unchanged
```

`removeIf` on numbers:

```
[1 -> 2 -> 3 -> 4 -> 5 -> 6]      removeIf(n -> n % 2 == 0)
-> returns 3, list becomes [1 -> 3 -> 5]
```

**Reversing**

```
[A -> B -> C -> D]     reverse()    ->  [D -> C -> B -> A]
[A -> B -> C]          reversed()   ->  returns [C -> B -> A], original still [A -> B -> C]
[]                     reverse()    ->  []          (must not throw)
[A]                    reverse()    ->  [A]
```

**The two-pointer answers**

```
[A -> B -> C -> D -> E]   findMiddle()   ->  "C"
[A -> B -> C -> D]        findMiddle()   ->  "C"   (the SECOND middle)
[A]                       findMiddle()   ->  "A"
[A -> B]                  findMiddle()   ->  "B"

[A -> B -> C -> D -> E]   nthFromEnd(1)  ->  "E"
[A -> B -> C -> D -> E]   nthFromEnd(3)  ->  "C"
```

**Edge cases that must behave, not crash**

```
[]                  size() -> 0        isEmpty() -> true      toString() -> "[]"
[]                  first(), last(), removeFirst(), removeLast(), findMiddle()
                    -> all throw NoSuchElementException
[A -> B]            get(5)      -> throws IndexOutOfBoundsException
[A -> B]            insertAt(-1, "X")  -> throws IndexOutOfBoundsException
[A -> null -> C]    indexOf(null) -> 1   (nulls are legal elements)
```

## 4. Constraints and rules

- **Java 21**, no third-party collections. Lombok may be used for boilerplate on
  the node class; it is not required.
- The element type is a generic parameter `T`. No `Object` fields, no casting on
  the way out, no `instanceof` on elements.
- **`null` is a legal element.** Every comparison must survive it — that rules
  out `a.equals(b)` written the naive way.
- Every operation must leave the structure **consistent**: the head, the last
  node and the stored count must all agree afterwards. Removing the only element
  of a one-element list, and removing the last element, are the two cases that
  catch almost everybody.
- The list is **not** required to be thread-safe, and must **not** be made to
  implement `java.util.List`.
- Reversal must be genuinely in place: no second list, no array, no recursion
  that grows a stack frame per element if you want to keep the O(1) space claim
  honest.

## 5. Required complexity

`n` is the number of elements, `i` an index, `k` the size of a bulk argument.

| Operation | Time | Extra space |
|---|---|---|
| `size`, `isEmpty` | O(1) | O(1) |
| `first`, `addFirst`, `removeFirst` | O(1) | O(1) |
| `last`, `addLast`, `add` | O(1) | O(1) |
| `get(i)`, `set(i)`, `insertAt(i)`, `removeAt(i)` | O(i) | O(1) |
| `indexOf`, `lastIndexOf`, `contains`, `remove(value)` | O(n) | O(1) |
| `removeLast` | O(n) | O(1) |
| `removeIf` | O(n) | O(1) |
| `clear` | O(1) | O(1) |
| `reverse`, `findMiddle`, `nthFromEnd`, `hasCycle` | O(n) | O(1) |
| `reversed`, `toList`, `toArray` | O(n) | O(n) |
| `addAll(k)` | O(k) | O(k) |

Two of those lines are worth staring at before you start:

- **`last` and `addLast` in O(1)** are impossible unless you keep something
  extra. Work out what, and then work out every place that extra thing has to be
  updated. (There are more of them than you expect. `removeIf` is one.)
- **`removeLast` in O(n)** is not a failure of your design. It is the structure
  being honest about what it is: knowing where the end is does not tell you what
  comes just before it.

## 6. What to think about before writing code

1. **What does the empty list look like?** Decide the representation first, then
   check every method against it. Most bugs in first attempts are an empty-list
   or one-element case, not a middle-of-the-list case.
2. **How do you delete a node you are standing on?** You cannot — you need the
   node *before* it, and there is no way back. What does that force your loops
   to carry?
3. **Where does a walk stop?** `while (cursor != null)` and
   `while (cursor.next != null)` end in different places, one node apart. Nearly
   every off-by-one in this exercise is a choice between those two.
4. **How do you find the middle without knowing the length**, and without going
   through the list twice? What if two cursors moved at different speeds?
5. **How do you find something `n` from the end** when you can only move
   forwards? What if two cursors started `n` apart?
6. **Why not just call `get(i)` in a loop** when you need to visit everything?
   Work out the total cost of that loop before you write it.

## 7. Hints, in increasing order of spoiler

<details>
<summary>Hint 1 — the shape of the class</summary>

You need a small node type holding a value and a `next`, and the list itself
needs to remember the first node. Everything else is a convenience, and each
convenience you add is one more thing to keep correct.
</details>

<details>
<summary>Hint 2 — deleting</summary>

Every deletion boils down to: find the node *before* the victim, and point its
`next` past the victim. The head is the special case, because it has no node
before it — which is why almost every removal method starts with an `if` about
index zero.
</details>

<details>
<summary>Hint 3 — reversing</summary>

You need three cursors, not two: the node behind you, the node you are on, and
the node ahead. The third one has to be saved *before* you change the current
node's arrow, because changing it destroys your only route to the rest of the
list.
</details>

<details>
<summary>Hint 4 — the middle</summary>

Two cursors from the head. One takes a single step per iteration, the other
takes two. Think about where the slow one is standing when the fast one runs
out of list.
</details>

<details>
<summary>Hint 5 — n from the end</summary>

Same two cursors, but instead of different speeds, give them a head start:
move one of them `n` steps first, then move both at the same pace.
</details>

<details>
<summary>Hint 6 — cycles</summary>

Two runners on a circular track, one twice as fast as the other, must eventually
meet. Two runners on a straight track never do, because the fast one leaves.
</details>

## 8. How to check your answer

Once you have written your own version, run this project's test suite against
it. Drop your class into `src/main/java/org/jk/dsa/learning/` (keeping the class
name), then:

```bash
./gradlew test
```

81 tests will tell you exactly which case you have not thought about yet. The
groups are named, so failures point at a specific area:

```bash
./gradlew test --tests '*Removing*'
./gradlew test --tests '*Two-pointer*'
```

If you would rather not touch this project's sources, copy the test file into
your own project instead — it depends on nothing but the class under test.

## 9. Follow-up problems

Natural next steps once everything passes, roughly in order of difficulty:

1. **Detect the cycle's start**, not just its existence: return the first node
   that is part of the loop.
2. **Merge two sorted lists** into one sorted list, without creating new nodes.
3. **Sort the list** with merge sort. Linked lists merge-sort beautifully —
   splitting a list is O(1) once you know the middle, and merging needs no extra
   array at all.
4. **Remove duplicates**, first from a sorted list (easy, O(n), O(1) space) and
   then from an unsorted one (what does O(n) time cost you in memory?).
5. **Reverse only the sub-list between two positions**, in one pass.
6. **Check whether the list is a palindrome** in O(n) time and O(1) space.
   (Middle, then reverse, then compare — and then put it back.)
7. **Make it doubly linked** and re-derive the complexity table. Which rows
   change, and what did the extra pointer per node cost you?

## 10. Common mistakes

| Mistake | What it looks like |
|---|---|
| Forgetting the cached last-node reference when the list becomes empty | append after emptying the list appends to a node that is no longer in it |
| Forgetting it when the *last* element is removed | `removeAt(size - 1)` "works", then the next append vanishes |
| Losing the rest of the chain during reversal | reversed list has one element, or the program hangs |
| Using `equals` directly instead of a null-safe comparison | `NullPointerException` the moment a `null` element is stored |
| Calling `get(i)` inside a loop over the whole list | correct output, quietly quadratic |
| Counting elements by walking when the count is already stored | `size()` becomes O(n) for no reason |
| Returning the *first* of two middles | fine — but be deliberate about it, and document which convention you chose |
| Recursion for reverse | elegant, but O(n) stack; on a long list it ends in `StackOverflowError` |
