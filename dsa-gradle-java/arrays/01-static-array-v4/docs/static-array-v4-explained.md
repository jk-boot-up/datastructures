# Static Array (Generic, Recursive), Explained

## In one sentence

The generic recursive static array holds any comparable type, compares with equals and compareTo, and writes each operation as one element's work plus a call on the rest; the time is unchanged and the extra space is the recursion depth.

## The picture

![linearSearch("Thu") goes one call deeper per element, asking equals, until the match](images/structure.png)

*linearSearch("Thu") goes one call deeper per element, asking equals, until the match*

## The everyday idea

Picture a queue of seven people, each holding a card. You want to know who holds a card that matches yours. You ask the first person to compare their card with yours. If it does not match, they ask the person behind them the same question and wait. The cards may be anything, numbers, names, photographs: each person just knows how to compare two cards of that kind. When someone finds a match, or the queue runs out, the answer travels back up the queue to you. While the question travels down, everyone asked is standing there waiting: that is the call stack.

## The story

### Two arrays that must agree

![Two arrays, and only our memory keeps them together](images/story-1-1.png)

**Two arrays, and only our memory keeps them together** An array keeps many values side by side, in one block of memory. A weather station has a week of temperatures in one array, and the names of the days in another. That works, until somebody sorts one array and forgets the other. Then every day has the wrong temperature, and nothing warns us.

What the demo printed:

```
temperatures: [21, 23, 19, 25, 24, 22, 20]
days, in a second array: [Mon, Tue, Wed, Thu, Fri, Sat, Sun]
sort or shorten one and forget the other, and every day has the wrong temperature
yet both came from one class: <Integer> in one, <String> in the other
```

### One array of whole readings

![Day and temperature are one element](images/story-2-1.png)

**Day and temperature are one element** It is better to keep the day and the temperature together, as one reading. For that, the array must be able to hold any type, not only numbers. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in. Everything else about the array stays the same.

What the demo printed:

```
[Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
get(3) = Thu 25 C: 1 step, day and temperature together
putting a String in this array does not compile, so the mistake never runs
the array holds references: an int is boxed into an Integer object first
```

### The hottest day

![Six comparisons for seven days](images/story-3-1.png)

**Six comparisons for seven days** Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday. Only the way of comparing two readings belongs to the reading; the search is the same for every type.

What the demo printed:

```
findMax() = index 3, Thu 25 C: 6 comparisons, depth 6
"hottest" comes from Reading.compareTo, which compares temperatures; the array only calls it
```

### One after another

![Linear search: five comparisons](images/story-4-1.png)

**Linear search: five comparisons** Now we look for a day with twenty four degrees. In a week that is in no special order, there is only one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This is called linear search.

What the demo printed:

```
linear search: index 4 after 5 comparisons, depth 5
```

### Half of it at a time

![Binary search: two comparisons](images/story-5-1.png)

**Binary search: two comparisons** If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a million readings, it needs only about twenty.

What the demo printed:

```
binary search in the sorted copy [19, 20, 21, 22, 23, 24, 25]: index 5 after 2 comparisons, depth 2
```

### Making room

![Five readings move to the right](images/story-6-1.png)

**Five readings move to the right** A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to shoulder. So the last one moves one place to the right, then the one before it, and so on, until the place is free. Five readings move, for one that is added.

What the demo printed:

```
insertAt(2): 5 shifts, one call each: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
deleteAt(0): 7 shifts, one call each: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse(): 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### Closing a gap

![Seven readings move to the left](images/story-7-1.png)

**Seven readings move to the left** The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

What the demo printed:

```
insertAt(2): 5 shifts, one call each: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
deleteAt(0): 7 shifts, one call each: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse(): 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### No room left

![The capacity never changes](images/story-8-1.png)

**The capacity never changes** Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of this array was chosen at the beginning, and it never changes. That is why it is called a static array. The program must say no, and it must not write past the end.

What the demo printed:

```
insertAt on a full array: overflow: the array is full (10 of 10)
```

### A million readings

![Halving keeps the stack of calls small](images/story-9-1.png)

**Halving keeps the stack of calls small** Every loop can be written as a function that calls itself. But is it wise? Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. Binary search is different. A million can be halved only about twenty times, so only twenty calls wait. Recursion is fine when the calls are few, and long arrays are walked with loops.

What the demo printed:

```
binary search: 20 comparisons, depth 20: halving keeps the call stack small
linear search: StackOverflowError, because every element needs its own waiting call
a loop does the same search with one variable, so long arrays are walked with loops
```

### Reading and searching

![O(n) against O(log n)](images/story-10-1.png)

**O(n) against O(log n)** Let us collect what everything costs. Reading or changing one place is one step, always. Linear search finds the first reading in one comparison, needs four on average, and seven at worst, one for each reading. So it grows with the array, and we write O of n. Binary search needs three at worst, and grows only with the logarithm, O of log n. But the array must be sorted.

What the demo printed:

```
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
get and update: 1 step in every case
```

### Adding, taking out, and space

![O(1) at the end, O(n) at the front](images/story-11-1.png)

**O(1) at the end, O(n) at the front** Adding at the end moves nothing, and adding at the front moves everything. On average, half of the readings move, so both adding and taking out are O of n. As for space, each comparison or shift needs one waiting call, so walking along the array costs memory too. To sum up: an array reaches any place in one step, because its elements stand side by side. The price is that they have to move together, and that the block never grows.

What the demo printed:

```
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: one call-stack frame for each comparison or shift
already in Java: ArrayList<E> and Arrays.asList hold any type; a plain T[] is what they are built on
```

## The operations in code

### Linear search with equals

```java
/** Linear search with {@code equals}: is the key at i? If not, search from i + 1. O(n) time, O(n) stack. */
public int linearSearch(T key) {
    return linearSearch(key, 0);
}

private int linearSearch(T key, int i) {
    if (i == n) {
        return -1;                 // base case: searched everything
    }
    steps.enter();
    steps.compare();
    int result = arr[i].equals(key) ? i : linearSearch(key, i + 1);
    steps.exit();
    return result;
}
```

Two base cases: no elements left (-1), and a match, found with `equals`, which compares contents. Otherwise the call passes the rest of the array, `i + 1`, to the next call. One frame per element examined.

### Binary search with compareTo

```java
/** Binary search with {@code compareTo} on a sorted array: search only the half that can hold the key. O(log n) time and stack. */
public int binarySearch(T key) {
    return binarySearch(key, 0, n - 1);
}

private int binarySearch(T key, int low, int high) {
    if (low > high) {
        return -1;                 // base case: the range is empty
    }
    steps.enter();
    int mid = low + (high - low) / 2;
    steps.compare();
    int c = arr[mid].compareTo(key);   // negative: arr[mid] < key; zero: equal; positive: >
    int result;
    if (c == 0) {
        result = mid;
    } else if (c < 0) {
        result = binarySearch(key, mid + 1, high);
    } else {
        result = binarySearch(key, low, mid - 1);
    }
    steps.exit();
    return result;
}
```

`compareTo` returns negative, zero or positive, which decides the half. The base case is an empty range. Each call halves the range, so the depth is about log2(n): 3 for 7 names, 20 for a million.

### Find maximum

```java
/** The index of the largest element by {@code compareTo}: the larger of arr[i] and the largest of the rest. O(n) time and stack. */
public int findMax() {
    return n == 0 ? -1 : findMax(0);
}

private int findMax(int i) {
    if (i == n - 1) {
        return i;                  // base case: one element is its own maximum
    }
    steps.enter();
    int restMax = findMax(i + 1);
    steps.compare();
    int result = arr[i].compareTo(arr[restMax]) >= 0 ? i : restMax;
    steps.exit();
    return result;
}
```

The base case is the last element. Every other call first finds the maximum of the rest, then compares it with its own element using `compareTo`, on the way back up. The element's own `compareTo` decides the order: temperature for readings, alphabetical for names.

### Deletion

```java
/**
 * Deletion at {@code pos}: shift arr[pos+1..n-1] left recursively, then clear the freed place.
 * O(n - pos) time and stack.
 *
 * @return the deleted element
 * @throws IllegalStateException "underflow" when the array is empty
 */
public T deleteAt(int pos) {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the array is empty");
    }
    checkIndex(pos);
    T deleted = arr[pos];
    shiftLeft(pos);
    arr[n - 1] = null;             // no reference left behind, so the object can be freed
    n--;
    return deleted;
}

private void shiftLeft(int i) {
    if (i >= n - 1) {              // base case: reached the last element
        return;
    }
    steps.enter();
    arr[i] = arr[i + 1];
    steps.shift();
    shiftLeft(i + 1);
    steps.exit();
}
```

`shiftLeft` moves `arr[i + 1]` into `arr[i]` and recurses on `i + 1`, stopping at the last element. Afterwards the freed place is set to `null`, so the deleted object is not kept alive by the array.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Traverse | Visit arr[i], then traverse from i + 1 | O(n) / O(n) / O(n) | O(n) | O(1) | 7 reads, depth 7, for each type |
| Access `get(i)` / update | One address calculation (not recursive) | O(1) / O(1) / O(1) | O(1) | O(1) | 1 step |
| Insert `insertAt(pos, x)` | shiftRight from the last element down to pos | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 5 shifts at depth 5 |
| Delete `deleteAt(pos)` | shiftLeft from pos, then set the freed place to null | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 7 shifts at depth 7 |
| Linear search | arr[i].equals(key)? If not, search from i + 1 | O(1) / O(n) / O(n) | O(n) | O(1) | 4 equals calls at depth 4 to find "Thu" |
| Binary search (sorted) | compareTo with the middle, search one half | O(1) / O(log n) / O(log n) | O(log n) | O(1) | 3 calls for "Thu"; 20 on 1,000,000 |
| Find maximum | compareTo arr[i] with the maximum of the rest | O(n) / O(n) / O(n) | O(n) | O(1) | 6 compareTo calls at depth 6 |
| Reverse | Swap the ends, reverse the middle | O(n) / O(n) / O(n) | O(n / 2) | O(1) | 3 swaps at depth 3 |

## Compared with related structures

The four static-array projects side by side (n elements):

| Property | Generic, recursive (this) | Generic, loops | int, recursive | int, loops |
| --- | --- | --- | --- | --- |
| Element types | any Comparable T | any Comparable T | int | int |
| Compares with | equals, compareTo | equals, compareTo | ==, < | ==, < |
| Traverse, linear search | O(n) time, O(n) stack | O(n) time, O(1) space | O(n) time, O(n) stack | O(n) time, O(1) space |
| Binary search | O(log n) time and stack | O(log n) time, O(1) space | O(log n) time and stack | O(log n) time, O(1) space |
| Insert / delete at front | O(n), O(n) stack | O(n), O(1) space | O(n), O(n) stack | O(n), O(1) space |
| A million elements | linear recursion overflows | fine | linear recursion overflows | fine |

## The verdict

This is the shape of most textbook code for trees and heaps: generic, recursive, and comparing with compareTo. On arrays, keep recursion for logarithmic depth such as binary search, and use loops for linear passes over large data.

## How to recognise it in code you did not write

- `class X<T extends Comparable<T>>` with private methods that call themselves.
- `arr[i].equals(key)` and `arr[mid].compareTo(key)` inside a recursive method.
- A base case such as `if (i == n) return -1;` at the top.

## Where you have already met this

- Recursive generic methods in textbooks, such as `<T extends Comparable<T>> int binarySearch(T[] a, T key, int low, int high)`.
- `Comparable<T>` on `String`, `Integer` and `LocalDate`.
- Any `StackOverflowError` from a method that called itself too deeply.
