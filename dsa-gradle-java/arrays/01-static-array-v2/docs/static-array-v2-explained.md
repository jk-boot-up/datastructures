# Static Array (Recursive), Explained

## In one sentence

A recursive array operation handles one element, or one half, and calls itself for the rest until a base case; it does the same work as the loop but keeps one stack frame per waiting call, so its extra space is the recursion depth: O(n) for linear passes and O(log n) for binary search.

## The picture

![sum(0) waits for sum(1), which waits for sum(2) ... down to the base case sum(7) = 0](images/structure.png)

*sum(0) waits for sum(1), which waits for sum(2) ... down to the base case sum(7) = 0*

## The everyday idea

Picture a queue of seven people, and you want the total of the money in their pockets. You ask the first person. They do not count everyone; they ask the person behind them "what is the total from you to the end?", and wait. That person asks the next, and waits too. The last person has nobody behind, so they answer straight away with their own amount: that is the base case. Then the answers travel back up the queue, each person adding their own amount before passing it on. While the question travels down, everyone is standing there waiting: seven people waiting is seven frames on the call stack.

## The story

### A week in one array

![Seven readings, ten places](images/story-1-1.png)

**Seven readings, ten places** An array keeps many values side by side, in one block of memory. This one holds a week of temperatures, from Monday to Sunday. It has ten places, and seven are in use. Any of them can be reached in a single step, because the computer calculates where it is.

What the demo printed:

```
the sum of the week = the first day + the sum of the rest
sum(0) = 21 + sum(1)
sum(1) = 23 + sum(2)
sum(2) = 19 + sum(3)
sum(3) = 25 + sum(4)
sum(4) = 24 + sum(5)
sum(5) = 22 + sum(6)
sum(6) = 20 + sum(7)
sum(7) = 0   <- base case: no elements left
sum() = 154, with 7 calls waiting on the call stack at the deepest point
```

### The total, one day at a time

![Seven days, seven calls that wait](images/story-2-1.png)

**Seven days, seven calls that wait** How can we add up the week without a loop? The total from Monday is Monday's temperature, plus the total from Tuesday. The total from Tuesday is Tuesday's temperature, plus the total from Wednesday. The function calls itself for a shorter and shorter week, until no days are left. This is called recursion. Each call waits for the answer of the next one.

What the demo printed:

```
sum() = 154, with 7 calls waiting on the call stack at the deepest point
```

### The hottest day

![Six comparisons for seven days](images/story-3-1.png)

**Six comparisons for seven days** Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday.

What the demo printed:

```
findMax() = index 3, 25 C: 6 comparisons, depth 6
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
insertAt(2): 5 shifts, one call each: [21, 23, 18, 19, 25, 24, 22, 20]
deleteAt(0): 7 shifts, one call each: [23, 18, 19, 25, 24, 22, 20]
reverse(): 3 swaps, from the ends inward: [20, 22, 24, 25, 19, 18, 23]
```

### Closing a gap

![Seven readings move to the left](images/story-7-1.png)

**Seven readings move to the left** The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

What the demo printed:

```
insertAt(2): 5 shifts, one call each: [21, 23, 18, 19, 25, 24, 22, 20]
deleteAt(0): 7 shifts, one call each: [23, 18, 19, 25, 24, 22, 20]
reverse(): 3 swaps, from the ends inward: [20, 22, 24, 25, 19, 18, 23]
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
already in Java: int[] itself, and java.util.Arrays, which uses loops
```

## The operations in code

### Sum: the simplest recursion

```java
/** The sum: arr[i] plus the sum of the rest. O(n) time and stack. */
public long sum() {
    return sum(0);
}

private long sum(int i) {
    if (i == n) {
        return 0;                  // base case: the sum of no elements is 0
    }
    steps.enter();
    steps.read();
    long result = arr[i] + sum(i + 1);
    steps.exit();
    return result;
}
```

The base case is `i == n`: the sum of no elements is 0. The recursive case adds `arr[i]` to the sum of the rest. The addition cannot happen until `sum(i + 1)` returns, so all seven calls wait on the stack together: depth 7, O(n) extra space, where the loop needed one variable.

### Traversal

```java
/** Traversal: element i, then the rest from i + 1. O(n) time, O(n) stack. */
public String traverse() {
    StringBuilder s = new StringBuilder("[");
    traverse(0, s);
    return s.append(']').toString();
}

private void traverse(int i, StringBuilder s) {
    if (i == n) {                  // base case: no elements left
        return;
    }
    steps.enter();
    steps.read();
    if (i > 0) {
        s.append(", ");
    }
    s.append(arr[i]);
    traverse(i + 1, s);            // recursive case: the rest of the array
    steps.exit();
}
```

The same shape as sum: visit element i, then traverse the rest. The recursive call is the last statement (tail recursion), but Java still keeps every frame.

### Insertion at a position

```java
/**
 * Insertion at {@code pos}: shift arr[pos..n-1] right recursively, then store. The recursion
 * starts at the last element, so each element is moved before its place is overwritten.
 * O(n - pos) time and stack.
 *
 * @throws IllegalStateException "overflow" when the array is full
 */
public void insertAt(int pos, int value) {
    if (isFull()) {
        throw new IllegalStateException("overflow: the array is full (" + arr.length + " of " + arr.length + ")");
    }
    if (pos < 0 || pos > n) {
        throw new IndexOutOfBoundsException("position " + pos + " outside 0.." + n);
    }
    shiftRight(n - 1, pos);
    arr[pos] = value;
    steps.write();
    n++;
}

private void shiftRight(int i, int pos) {
    if (i < pos) {                 // base case: every element from pos onwards has moved
        return;
    }
    steps.enter();
    arr[i + 1] = arr[i];
    steps.shift();
    shiftRight(i - 1, pos);
    steps.exit();
}
```

`shiftRight(i, pos)` moves `arr[i]` one place right and then shifts the elements before it; it starts at the last element, `n - 1`, so every element moves before its old place is overwritten, just as the loop runs from the end. The base case is `i < pos`: everything from `pos` onwards has moved. n - pos shifts, n - pos frames deep.

### Deletion at a position

```java
/**
 * Deletion at {@code pos}: shift arr[pos+1..n-1] left recursively. O(n - pos) time and stack.
 *
 * @return the deleted element
 * @throws IllegalStateException "underflow" when the array is empty
 */
public int deleteAt(int pos) {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the array is empty");
    }
    checkIndex(pos);
    int deleted = arr[pos];
    shiftLeft(pos);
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

The mirror image: `shiftLeft(i)` moves `arr[i + 1]` into `arr[i]` and recurses on `i + 1`, stopping at the last element.

### Linear search

```java
/** Linear search: is the key at i? If not, search from i + 1. O(n) time, O(n) stack. */
public int linearSearch(int key) {
    return linearSearch(key, 0);
}

private int linearSearch(int key, int i) {
    if (i == n) {
        return -1;                 // base case: searched everything
    }
    steps.enter();
    steps.compare();
    int result = arr[i] == key ? i : linearSearch(key, i + 1);
    steps.exit();
    return result;
}
```

Two base cases: `i == n` (searched everything, return -1), and a match (return i). Otherwise search from i + 1. Finding 24 at index 4 takes 5 calls; searching a million elements needs a million frames, and overflows.

### Binary search

```java
/** Binary search on a sorted array: search only the half that can hold the key. O(log n) time and stack. */
public int binarySearch(int key) {
    return binarySearch(key, 0, n - 1);
}

private int binarySearch(int key, int low, int high) {
    if (low > high) {
        return -1;                 // base case: the range is empty
    }
    steps.enter();
    int mid = low + (high - low) / 2;
    steps.compare();
    int result;
    if (arr[mid] == key) {
        result = mid;
    } else if (arr[mid] < key) {
        result = binarySearch(key, mid + 1, high);
    } else {
        result = binarySearch(key, low, mid - 1);
    }
    steps.exit();
    return result;
}
```

The base case is an empty range, `low > high`. Each call compares with the middle and calls itself on one half only, so the depth is at most about log2(n) + 1: 20 for a million elements. This is the recursion that is always safe to use.

### Find maximum

```java
/** The index of the largest element: the larger of arr[i] and the largest of the rest. O(n) time and stack. */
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
    int result = arr[i] >= arr[restMax] ? i : restMax;
    steps.exit();
    return result;
}
```

The base case is the last element, which is its own maximum. Every other call first finds the maximum of the rest, then compares it with its own element on the way back up, so the comparisons happen as the calls return.

### Reversal

```java
/** Reverses in place: swap the two ends, then reverse what is between them. O(n) time, O(n / 2) stack. */
public void reverse() {
    reverse(0, n - 1);
}

private void reverse(int i, int j) {
    if (i >= j) {
        return;                    // base case: zero or one element in the middle
    }
    steps.enter();
    int t = arr[i];
    arr[i] = arr[j];
    arr[j] = t;
    steps.swap();
    reverse(i + 1, j - 1);
    steps.exit();
}
```

Swap the two ends, then reverse the part between them. The base case is `i >= j`: zero or one element left in the middle. n / 2 swaps, n / 2 frames.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Traverse | Visit arr[i], then traverse from i + 1 | O(n) / O(n) / O(n) | O(n): depth n | O(1) | 7 reads, depth 7 |
| Access `get(i)` | Return arr[i], by address calculation (not recursive) | O(1) / O(1) / O(1) | O(1) | O(1) | 1 step |
| Update `update(i, x)` | Replace arr[i] (not recursive) | O(1) / O(1) / O(1) | O(1) | O(1) | 1 step |
| Insert `insertAt(pos, x)` | shiftRight from the last element down to pos, then store x | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 5 shifts at depth 5 to insert at index 2 of 7 |
| Delete `deleteAt(pos)` | shiftLeft from pos up to the end | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 7 shifts at depth 7 to delete index 0 of 8 |
| Linear search | Is the key at i? If not, search from i + 1 | O(1) / O(n) / O(n) | O(n) | O(1) | 5 comparisons at depth 5 to find 24 |
| Binary search (sorted) | Compare with the middle, search one half | O(1) / O(log n) / O(log n) | O(log n) | O(1) | 3 comparisons at depth 3; 20 at depth 20 on 1,000,000 |
| Find maximum | The larger of arr[i] and the maximum of the rest | O(n) / O(n) / O(n) | O(n) | O(1) | 6 comparisons at depth 6 |
| Sum | arr[i] plus the sum of the rest; 0 when none are left | O(n) / O(n) / O(n) | O(n) | O(1) | 154 at depth 7 |
| Reverse | Swap the two ends, reverse what is between them | O(n) / O(n) / O(n) | O(n / 2) = O(n) | O(1) | 3 swaps at depth 3 |

## Compared with related structures

The recursive array against the same array written with loops (the `static-array-v1` project), and against the related structures (n elements):

| Operation | Recursive static array | Iterative static array | Singly linked list |
| --- | --- | --- | --- |
| Access element i | O(1) time, O(1) space | O(1) time, O(1) space | O(n) time |
| Traverse, sum, maximum | O(n) time, O(n) stack | O(n) time, O(1) space | O(n) time |
| Linear search | O(n) time, O(n) stack | O(n) time, O(1) space | O(n) time |
| Binary search (sorted) | O(log n) time, O(log n) stack | O(log n) time, O(1) space | not possible: no middle to jump to |
| Insert or delete at the front | O(n) shifts, O(n) stack | O(n) shifts, O(1) space | O(1) |
| A million elements | linear recursion: StackOverflowError | fine | fine with loops |
| Code | matches the textbook definition | slightly longer, no stack cost |  |

## The verdict

Learn recursion here, where it is easiest to trace, because trees, graphs and divide-and-conquer algorithms depend on it. In real code on arrays, use recursion when the depth is logarithmic, as in binary search, and loops for linear passes, which in Java would overflow the stack on large inputs.

## How to recognise it in code you did not write

- A method that calls itself with `i + 1`, or with `low` and `high` for half the range.
- An `if` at the top returning without a call: the base case.
- A public method with fewer parameters that starts the recursion, such as `sum()` calling `sum(0)`.

## Where you have already met this

- The definition of factorial: n! = n x (n - 1)!, with 0! = 1 as the base case.
- Any `StackOverflowError` from a method that called itself with no base case.
- Merge sort and quicksort, which recurse on halves of an array.
