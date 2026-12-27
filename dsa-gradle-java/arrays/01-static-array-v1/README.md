# Static Array

**A static array keeps its values side by side in memory, so it can reach any one of them in a single step. The price is that its size is fixed, and making room in the middle means moving values along.**

![int arr[10] with n = 7: elements at indexes 0 to 6, three free places](docs/images/structure.png)

*int arr[10] with n = 7: elements at indexes 0 to 6, three free places*

A **static array** is a row of places in memory, side by side, each holding one value of the same type. Every place has a number, its **index**, and the first index is 0. In Java you create one with `new int[10]`; in C, with `int arr[10]`.

Because the places touch and are all the same size, the computer can work out where any of them is without searching. That is the array's great strength. Its weakness is that the number of places is fixed when it is created.

This project builds the operations every data-structures textbook lists for arrays: visit every element, read, change, insert, delete, search, find the largest, and reverse. All of them are written with simple loops. The next version, `static-array-v2`, writes the same operations with recursion.

> New to data structures? Read [Start here](../../START-HERE.md) first: it explains memory, references and counting steps in ten minutes.

## The versions of this project

The same structure is built more than once, and each version changes one idea. Take them in order.

| Version | What is new in it |
| --- | --- |
| **`static-array-v1`** (this one) | Start here: plain loops and one simple element type |
| [`static-array-v2`](../01-static-array-v2/README.md) | The same operations, written recursively |
| [`static-array-v3`](../01-static-array-v3/README.md) | The same structure with type parameters: any type of object |
| [`static-array-v4`](../01-static-array-v4/README.md) | Generic and recursive: any type of object, operations written recursively |

## The everyday idea

Picture a row of numbered lockers in a school corridor: locker 0, locker 1, locker 2, all the same size and all touching. If someone says "open locker 3", you do not search; you walk straight to it, because you know where locker 3 is. That is array access by index. To fit a new locker into the middle, every locker after it would have to move one place along, and the corridor has a fixed length: when it is full, there is no room for another.

## The worked example: A week of daily temperatures, one element per day

A weather station records one temperature a day, in whole degrees Celsius. The week is stored in an `int` array with 10 places: Monday at index 0 through Sunday at index 6, so n = 7, with 3 places spare. The demo then follows the station: it reads Thursday, corrects Saturday, looks for the day that was 24 degrees, searches a sorted copy, fits in a reading that was left out, throws out one that was wrong, runs out of room, and moves to a bigger array that can hold a month.

## Why it exists

Without an array, seven days are seven separate variables, and every question has to name them all. Finding the hottest day takes six comparisons written out by hand, and "the temperature on day 3" needs a branch for each day. An array gives the seven values one name and a number each, so one short loop answers the question for 7 values or for 7 million.

## New words

| Word | What it means here |
| --- | --- |
| **array** | A collection of elements of the same type in consecutive memory locations, accessed by index. |
| **element** | One value stored in the array; `arr[i]` is the element at index i. |
| **index** | The position of an element, from 0 to capacity - 1. The first element is at index 0. |
| **base address** | The memory address of `arr[0]`. The address of `arr[i]` is base address + i x element size. |
| **capacity (MAX)** | The number of places the array has, fixed when it is created: 10 here. |
| **size (n)** | The number of elements actually stored, in `arr[0]` to `arr[n-1]`: 7 here. |
| **traversal** | Visiting every element once, from index 0 to n - 1. |
| **shift** | Moving an element one position left or right to open or close a gap during insertion or deletion. |
| **overflow and underflow** | Inserting into a full array (overflow) or deleting from an empty one (underflow). |

## The story the demo tells

Run the demo and it follows the example from start to finish, printing the real numbers that the tests check:

```bash
./gradlew run
```

| What happens | What it shows |
| --- | --- |
| A week in seven variables | Without an array: six hand-written comparisons to find the hottest day, and a seven-branch switch for 'day number 3'. |
| The same week in one array | Capacity 10, n = 7, 40 bytes in one block; the address of arr[3] is base + 3 x 4, so reading Thursday and correcting Saturday take 1 step each. |
| Which day was 24 degrees? | A value has no address, so linear search looks from the start: 5 comparisons to find 24, all 7 to learn that 30 never happened. |
| Searching a sorted copy | Sorted from cold to hot, 24 is found in 3 comparisons by halving; on a million readings that is 20 comparisons against 1,000,000. |
| A reading that was left out | Tuesday evening's 18 belongs at index 2: insertAt(2, 18) shifts 5 readings right to make room. |
| A reading that was wrong | Monday's 21 is thrown out: deleteAt(0) shifts all 7 later readings left to close the gap, the worst case. |
| No room left | Three new readings go on the end with no shifts and fill the array; at n = 10 the next insertion is an overflow. |
| Moving to a bigger array | To keep a month, a new array of 31 places is created and all 10 readings are copied across; then 30 fits. |
| Good days and bad days | Every search, insertion and deletion on a week of 7 readings, measured: the best, the average and the worst case of each. |

The whole story is drawn step by step in [the explained walkthrough](docs/static-array-v1-explained.md) and in [the animation](docs/animation.html).

## The operations, and what they cost

Time is given for the best, average and worst case in Big-O notation (START-HERE.md explains it by counting steps); the last column is what the demo actually counted, so every formula can be checked against a real number.

| Operation | What it does | Time: best / average / worst | Extra space | Steps counted in the demo |
| --- | --- | --- | --- | --- |
| Traverse | Visit arr[0] to arr[n-1] once | O(n) / O(n) / O(n) | O(1) | 7 reads for the week |
| Access `get(i)` | Return arr[i], by address calculation | O(1) / O(1) / O(1) | O(1) | 1 step, for any i and any n |
| Update `update(i, x)` | Replace arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert `insertAt(pos, x)` | Shift arr[pos..n-1] right, store x | O(1) at the end / O(n) / O(n) at the front | O(1) | 5 shifts to insert at index 2 of 7 |
| Delete `deleteAt(pos)` | Shift arr[pos+1..n-1] left | O(1) at the end / O(n) / O(n) at the front | O(1) | 7 shifts to delete index 0 of 8 |
| Linear search | Compare with each element in turn | O(1) / O(n) / O(n) | O(1) | 5 comparisons to find 24; 7 to learn 30 is absent |
| Binary search (sorted) | Compare with the middle, discard half, repeat | O(1) / O(log n) / O(log n) | O(1) | 3 comparisons on the sorted week; 20 on 1,000,000 |
| Find maximum | Compare each element with the largest so far | O(n) / O(n) / O(n) | O(1) | 6 comparisons for the week (n - 1) |
| Reverse | Swap arr[i] and arr[n-1-i] moving inward | O(n) / O(n) / O(n) | O(1) | n / 2 swaps |
| Grow | Impossible in place: allocate a bigger array and copy | O(n) / O(n) / O(n) | O(n) | 10 copies to grow from 10 to 31 places |

Extra space is the memory an operation needs besides the structure itself. A loop needs a fixed amount, O(1); a recursive operation needs one call-stack frame for every call still waiting, so its extra space is the depth of the recursion.

## Best, average and worst case

The same operation can be cheap one day and expensive the next, depending on where the element is. The **best case** is the luckiest it can be, the **worst case** is the unluckiest, and the **average case** is what you pay on average if every position is equally likely. The demo measures all three on a week of 7 readings by trying every reading and every position.

`n` is the number of elements. **Time** counts steps, and **space** counts the extra memory an operation needs on top of the array itself.

### Read or change by index

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(1) | 1 step | any index |
| **Average** | O(1) | 1 step | any index |
| **Worst** | O(1) | 1 step | any index |

**Space:** O(1) in every case. The address is calculated the same way for the first element and the last, so there is no good or bad day.

### Linear search

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(1) | 1 comparison | the value is at index 0 |
| **Average** | O(n) | 4 comparisons for 7 readings, (n + 1) / 2 | the value is equally likely to be anywhere |
| **Worst** | O(n) | 7 comparisons | the value is last, or not there at all |

**Space:** O(1) in every case: one index variable, however long the search takes.

### Binary search (sorted array)

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(1) | 1 comparison | the value is exactly in the middle |
| **Average** | O(log n) | 2.4 comparisons for 7 readings | the value is equally likely to be anywhere |
| **Worst** | O(log n) | 3 comparisons; 20 for 1,000,000 | the last half to be ruled out still holds the value, or it is missing |

**Space:** O(1) in every case: `low`, `high` and `mid`.

### Insert

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(1) | 0 shifts | at the end, with a place free |
| **Average** | O(n) | 3.5 shifts for 7 readings, n / 2 | every position is equally likely |
| **Worst** | O(n) | 7 shifts | at the front: every element moves |

**Space:** O(1) in every case: the shifting happens inside the array itself.

### Delete

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(1) | 0 shifts | the last element |
| **Average** | O(n) | 3 shifts for 7 readings, (n - 1) / 2 | every position is equally likely |
| **Worst** | O(n) | 6 shifts | the first element: all the others move |

**Space:** O(1) in every case: the shifting happens inside the array itself.

### Visit every element, find the largest, reverse

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(n) | 7 reads, 6 comparisons or 3 swaps | always |
| **Average** | O(n) | the same | always |
| **Worst** | O(n) | the same | always |

**Space:** O(1) in every case. The loop has to go through the elements whatever they hold, so all three cases are equal.

### Move to a bigger array

| | Time | Counted | When it happens |
| --- | --- | --- | --- |
| **Best** | O(n) | 10 copies for 10 readings | always |
| **Average** | O(n) | the same | always |
| **Worst** | O(n) | the same | always |

**Space:** O(n) in every case: the only operation here that needs a second array.

## The operations in code

### Traversal

```java
/** Traversal: visits every element from index 0 to n - 1 and lists them. O(n) time, O(1) space. */
public String traverse() {
    StringBuilder s = new StringBuilder("[");
    for (int i = 0; i < n; i++) {
        steps.read();
        if (i > 0) {
            s.append(", ");
        }
        s.append(arr[i]);
    }
    return s.append(']').toString();
}
```

One loop from 0 to n - 1: every element is visited exactly once, so traversal is O(n) time and O(1) space.

### Insertion at a position

```java
/**
 * Insertion at position {@code pos} (0 &lt;= pos &lt;= n): shifts {@code arr[pos..n-1]} one place
 * right, from the end backwards, then stores the value. O(n - pos) shifts.
 *
 * @throws IllegalStateException "overflow" when the array is full
 * @throws IndexOutOfBoundsException when pos is outside 0..n
 */
public void insertAt(int pos, int value) {
    if (isFull()) {
        throw new IllegalStateException("overflow: the array is full (" + arr.length + " of " + arr.length + ")");
    }
    if (pos < 0 || pos > n) {
        throw new IndexOutOfBoundsException("position " + pos + " outside 0.." + n);
    }
    for (int i = n - 1; i >= pos; i--) {
        arr[i + 1] = arr[i];
        steps.shift();
    }
    arr[pos] = value;
    steps.write();
    n++;
}
```

The loop runs from the last element down to `pos`, so each element moves into the empty place to its right; running it from `pos` upwards would overwrite elements before they are moved. The number of shifts is n - pos: the whole array for pos = 0, nothing for pos = n.

### Deletion at a position

```java
/**
 * Deletion at position {@code pos} (0 &lt;= pos &lt; n): shifts {@code arr[pos+1..n-1]} one place
 * left. O(n - pos - 1) shifts.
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
    for (int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
        steps.shift();
    }
    n--;
    return deleted;
}
```

The mirror image of insertion: the loop runs upwards from `pos`, each element moving into the place to its left, n - pos - 1 shifts.

### Linear search

```java
/** Linear search: the index of the first element equal to {@code key}, or -1. O(n), O(1) space. */
public int linearSearch(int key) {
    for (int i = 0; i < n; i++) {
        steps.compare();
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}
```

Compare with each element in turn and stop at the first match: 1 comparison in the best case, n in the worst, and n when the key is absent.

### Binary search

```java
/**
 * Binary search, for an array sorted in ascending order: compare with the middle element and
 * discard the half that cannot hold {@code key}. O(log n) comparisons, O(1) space.
 *
 * @return an index holding {@code key}, or -1
 */
public int binarySearch(int key) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;    // not (low + high) / 2, which can overflow
        steps.compare();
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
```

Only for a sorted array. Each comparison with the middle element discards half of the remaining range, so at most about log2(n) + 1 comparisons: 20 for a million elements. `mid` is computed as `low + (high - low) / 2`, because `(low + high) / 2` can overflow when both are large.

## Compared with related structures

How a static array compares with the structures it is usually weighed against (n elements):

| Operation | Static array | Dynamic array | Singly linked list |
| --- | --- | --- | --- |
| Access element i | O(1) | O(1) | O(n) |
| Insert or delete at the front | O(n) shifts | O(n) shifts | O(1) |
| Insert or delete at the end | O(1), until full | O(1) amortised | O(n), or O(1) with a tail pointer |
| Search (unsorted) | O(n) | O(n) | O(n) |
| Search (sorted) | O(log n), binary search | O(log n), binary search | O(n): no middle to jump to |
| Size | fixed at creation | grows by copying | grows one node at a time |
| Extra memory per element | none | spare capacity | one next pointer per node |
| Memory layout | consecutive | consecutive | scattered nodes |

## The code

```
src/main/java/com/jk/explore/staticarray/
├── Lines.java            The demo's printed lines, kept in one {@code StringBuilder} so the tests can check them
├── StaticArray.java      A static (fixed-capacity) array of integers with the operations of a data-structures textbook, written without recursion
├── StaticArrayDemo.java  Follows a weather station's list of temperatures from start to finish, printing the real step counts
├── StepCounter.java      Counts what an array operation costs, so the demo prints real numbers instead of claims: element reads and writes, comparisons, shifts (moving an element to the next position), swaps, and copies into a new array
└── WeekInVariables.java  The week without an array: seven separate variables, one per day
```

## Test

```bash
./gradlew test
```

29 tests in `DemoRunsTest`, `StaticArrayTest`. Every number the demo prints is asserted, and nothing depends on the clock, so every run gives the same result.

## Common mistakes

| The mistake | What goes wrong | The fix |
| --- | --- | --- |
| Counting indexes from 1 | Monday is read from `arr[1]` and skipped, and the last read goes past the end. | The first index is 0 and the last is n - 1. |
| Looping with `i <= n` | The last pass reads `arr[n]`, beyond the elements (or beyond the array, which throws `ArrayIndexOutOfBoundsException`). | Loop with `i < n`. |
| Shifting in the wrong direction on insertion | Shifting from `pos` upwards copies `arr[pos]` into every later place, overwriting the data. | Insertion shifts from the end down to `pos`; deletion shifts from `pos` up to the end. |
| Binary search on unsorted data | It discards the half that actually holds the key and reports -1. | Sort first, or use linear search. |
| `mid = (low + high) / 2` | For very large arrays `low + high` overflows `int` and becomes negative. | `mid = low + (high - low) / 2`. |

## Try it yourself

1. **Easy.** Write `int countAbove(int limit)` that returns how many elements are greater than `limit`. What is its time and space complexity?
2. **Medium.** Write `void insertSorted(int x)`, which inserts `x` into an array that is sorted ascending so that it stays sorted. How many shifts does inserting 22 into [19, 20, 21, 23, 24, 25, 26] take?
3. **Harder.** Binary search in this project returns any index holding the key. Write `int firstOccurrence(int key)` that returns the lowest index holding `key` in a sorted array with duplicates, still in O(log n).

The answers are in [docs/exercises.md](docs/exercises.md), below the questions, so they are not given away.

## When to use it

- The number of elements is known in advance and does not change much.
- You access elements by index, and need that access to be O(1).
- Memory must be compact: an array stores nothing but the elements.
- The data is sorted and searched often: binary search needs O(1) access to the middle.

## When not to

- The number of elements grows without a known limit: use a dynamic array.
- You insert or delete at the front or middle often: every later element shifts; a linked list does it in O(1) once positioned.
- Elements are looked up by a key rather than an index: use a hash table.

## Where you have already met this

- `String[] args` in every Java `main` method.
- Pixels of an image, the squares of a chess board, the days of a month.
- Inside Java's `ArrayList`, `HashMap` and `ArrayDeque`, which all store their data in arrays.

## Technologies and versions

| Technology | Version | Used for |
| --- | --- | --- |
| Java | 25 | the code (toolchain set in `build.gradle`; Gradle fetches JDK 25 if it is missing) |
| Gradle | 9.8.0 (wrapper) | build and run, nothing to install |
| JUnit | 6.1.3 | the tests |
| videokit | course tool | the narrated video and animation: Piper `en_US-amy-medium`, speed 0.8, longer pauses (the `amy-slow` voice) |

## Learning material

| Document | What it is for |
| --- | --- |
| [Start here](../../START-HERE.md) | the ideas every project relies on |
| [Problem statement](docs/problem-statement.md) | the situation and what the project must show |
| [Prerequisites](docs/prerequisites.md) | what you need to know first |
| [Static Array, explained](docs/static-array-v1-explained.md) | the whole story, picture by picture |
| [Animated walkthrough](docs/animation.html) | the structure changing step by step, narrated |
| [Cheat sheet](docs/cheat-sheet.md) | the whole structure on one page |
| [Exercises and answers](docs/exercises.md) | practice, easy to harder |
| [Session guide](docs/session.md) | a one-hour lesson |
| [Specification](docs/spec.md) | what this project must be true of |

### How the pieces fit

The demo calls the textbook operations on `StaticArray`, which keeps an `int[]` of fixed capacity and a count n, and reports every step to `StepCounter`.

![Static Array: the pieces](docs/images/architecture-diagram.png)

### The classes

`StaticArray` is the data structure; `StepCounter` measures it; `WeekInVariables` is the week before there was an array; `Lines` collects the demo's output.

![Static Array: the classes](docs/images/class-diagram.png)

### How the data moves

Check for overflow, shift from the end down to pos, store, increase n.

![Static Array: insertAt(pos, x)](docs/images/data-flow-diagram.png)

### Who calls whom, in order

Three comparisons, each halving the range.

![Static Array: binarySearch(24) on the sorted week](docs/images/sequence-diagram.png)

### Video

`video/static-array-v1-explained.mp4` (with `.m4a` audio and `.srt` subtitles) is built by `video/build_video.sh`. Rendered media is not committed.

## Where this sits

Part of the [data structures course](../../index.md), in *arrays*.
