# Dynamic Array (Generic, Recursive), Explained

## In one sentence

The generic recursive dynamic array stores references to any type, finds them with equals, and does every linear pass as a recursion, so its time is unchanged and its extra space is one frame per element.

## The picture

![A recursive resize copies references: copy(0) ... copy(3), then the base case copy(4)](images/structure.png)

*A recursive resize copies references: copy(0) ... copy(3), then the base case copy(4)*

## The everyday idea

Picture a warehouse list of addresses being copied onto a sheet twice as long by a line of helpers. The first helper copies line 0 and asks the next helper to copy the rest, then waits. Each helper copies one address and waits for the others. The furniture never moves; only addresses are copied. When a helper finds no lines left, everyone can go home. A list of a million lines would need a million helpers waiting in the corridor at once.

## The story

### How long should it be?

![Too short, or far too long](images/story-1-1.png)

**Too short, or far too long** A music player keeps a playlist in an array. But an array has a fixed length, and nobody knows how many songs will be added. With four places, the fifth song has nowhere to go. With ten thousand places, nearly all of them stay empty. We want an array that grows when it has to.

What the demo printed:

```
a plain array of 4 songs is full after 4, and the fifth has nowhere to go
room for 10,000 songs would nearly always be empty
```

### Size and capacity

![Four songs, and the array is full](images/story-2-1.png)

**Four songs, and the array is full** A dynamic array has a plain array inside, and remembers two numbers. The size is how many songs there are. The capacity is how many would fit. The new playlist has a capacity of four. The first four each song with its length go straight into the next free place, one step for each.

What the demo printed:

```
a new playlist: size 0, capacity 4
four songs: [Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Harbour (3:19)]
size 4, capacity 4: full
```

### Twice the room

![Four songs copied, one written](images/story-3-1.png)

**Four songs copied, one written** Now comes the fifth song, and there is no room. So a new array is made, twice as long, with eight places. The four songs are copied over one by one, the fifth is written behind them, and the old array is given back. That was five steps instead of one.

What the demo printed:

```
append(Lanterns): a new array of 8, 4 songs copied, 1 written; the copying is one call per song
```

### Why twice as long?

![Room for two more](images/story-4-1.png)

**Room for two more** The next song is easy again: there is room, and nothing is copied. Why twice as long, and not just one place longer? With one more place, every single song would mean copying the whole list again. By doubling, each copy buys as many free places as there were songs. The longer the list, the rarer the copying.

What the demo printed:

```
append(Fireflies): 0 copied, 1 written, because there is room again
```

### Moving a song to the front

![Five songs move to make room](images/story-5-1.png)

**Five songs move to make room** Everything else works as in any array. To find Harbour, we look at one song after another, four in all. To move it to the front, it is taken out, and two songs close the gap. Then five songs make room at the front. Reading a song by its number is still one single step.

What the demo printed:

```
linearSearch(Harbour) = 3: 4 comparisons, depth 4
deleteAt(3) = Harbour (3:19): 2 shifts left
insertAt(0): 5 shifts right
[Harbour (3:19), Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Lanterns (3:21), Fireflies (3:08)]
```

### Giving room back

![A quarter full: half as long](images/story-6-1.png)

**A quarter full: half as long** When songs are taken off, the array should not stay long for ever. When only a quarter of it is used, it is made half as long. Why not already at one half? Because then one song more and one song less could mean copying every time. And from an empty playlist, nothing can be taken: the program says so.

What the demo printed:

```
down to 2 songs in 8 places: only a quarter full, so the array halves to 4
deleteAtEnd() on an empty playlist: underflow: the array is empty
```

### Songs, numbers, anything

![Written once, used for any type](images/story-7-1.png)

**Written once, used for any type** The array does not care what it holds. Here it keeps whole songs, and in the next moment plain numbers, the lengths in seconds. The growing and the copying are the same. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

What the demo printed:

```
GenericRecursiveDynamicArray<Integer> for lengths in seconds: [180, 215]
appending a String to it does not compile; inside is an Object[], because Java cannot create new T[n]
search finds an equal Song, not only the same object, because it calls equals
```

### One call for each song

![One waiting call for each song](images/story-8-1.png)

**One waiting call for each song** Here the copying is written without a loop: copy one song, and then let the function call itself for the rest. For a playlist that is fine. Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. A loop needs only one variable, so long lists are copied with loops.

What the demo printed:

```
copying one song per call works for a playlist, but not for a million songs: StackOverflowError
each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none
```

### Adding a song

![O(1), spread over many songs](images/story-9-1.png)

**O(1), spread over many songs** What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but spread over all of them, each one is cheap.

What the demo printed:

```
append, 1,025 times: best 1, average 3.0, worst 1,025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
```

### Searching, and space

![Space O(n), at most about twice the songs](images/story-10-1.png)

**Space O(n), at most about twice the songs** Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n. Adding or taking out at the front moves every song, and at the end none. For space, the array may have twice as many places as songs, just after it has grown. The copying function also needs one waiting call for each song. To sum up: a dynamic array is an ordinary array that moves to a longer one before it is too late. Every programming language has one, and it is the list that you will use most.

What the demo printed:

```
search: best 1, average 513.0, worst 1,025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1,025 songs in 2,048 places just after doubling: the most waste there is while growing
already in Java: java.util.ArrayList
```

## The operations in code

### Resize with a recursive copy of references

```java
/** Allocates a new array and copies the references into it recursively. O(n) time and stack. */
private void resize(int newCapacity) {
    T[] newArr = newArray(newCapacity);
    copy(0, newArr);
    arr = newArr;
    resizes++;
}

private void copy(int i, T[] newArr) {
    if (i == size) {               // base case: every element copied
        return;
    }
    steps.enter();
    newArr[i] = arr[i];
    steps.copy();
    copy(i + 1, newArr);
    steps.exit();
}
```

`newArray` makes the `T[]` from an `Object[]`. `copy(i, newArr)` copies one reference and calls itself for `i + 1`, until the base case `i == size`. The objects are not copied: after the resize, every element is still the same object.

### Linear search with equals

```java
/** Linear search with {@code equals}: is the key at i? If not, search from i + 1. O(n) time, O(n) stack. */
public int linearSearch(T key) {
    return linearSearch(key, 0);
}

private int linearSearch(T key, int i) {
    if (i == size) {
        return -1;                 // base case: searched everything
    }
    steps.enter();
    steps.compare();
    int result = arr[i].equals(key) ? i : linearSearch(key, i + 1);
    steps.exit();
    return result;
}
```

Two base cases: no elements left, and a match found with `equals`. A separately made `Song` with the same title and length is found, because a record's `equals` compares fields.

### Deletion at a position

```java
/**
 * Deletion at {@code pos}: shiftLeft from pos to the end, then clear the freed place.
 *
 * @throws IllegalStateException "underflow" when the array is empty
 */
public T deleteAt(int pos) {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the array is empty");
    }
    checkIndex(pos);
    T deleted = arr[pos];
    shiftLeft(pos);
    arr[size - 1] = null;
    size--;
    shrinkIfQuarterFull();
    return deleted;
}

private void shiftLeft(int i) {
    if (i >= size - 1) {           // base case: reached the last element
        return;
    }
    steps.enter();
    arr[i] = arr[i + 1];
    steps.shift();
    shiftLeft(i + 1);
    steps.exit();
}
```

`shiftLeft` moves one reference and recurses on `i + 1`. Afterwards the freed place is set to `null`, so the deleted object can be garbage-collected.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | Steps, counted on the example |
| --- | --- | --- | --- | --- | --- |
| Traverse | Visit arr[i], then traverse from i + 1 | O(n) / O(n) / O(n) | O(n) | O(1) | depth 5 for 5 play counts |
| Access `get(i)` / update | One address calculation (not recursive) | O(1) / O(1) / O(1) | O(1) | O(1) | 1 step |
| Insert at end `append(x)` | Write arr[size]; recursive resize first when full | O(1) / O(1) amortised / O(n) when it resizes | O(1), or O(n) during a resize | O(1), plus the new array | 4 references at depth 4; 12 over 9 appends |
| Insert `insertAt(pos, x)` | shiftRight from the last element down to pos | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 9 shifts at depth 9 |
| Delete `deleteAt(pos)` | shiftLeft from pos, clear the freed place | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 4 shifts at depth 4 |
| Delete at end `deleteAtEnd()` | Clear arr[size-1]; recursive halving when a quarter full | O(1) / O(1) amortised / O(n) when it shrinks | O(1), or O(n) during a shrink | O(1) | 0 shifts |
| Linear search | arr[i].equals(key)? If not, search from i + 1 | O(1) / O(n) / O(n) | O(n) | O(1) | 7 equals calls at depth 7 |
| Shrink to fit | Recursive copy into exactly size places | O(n) / O(n) / O(n) | O(n) | O(1), plus the new array | 8 references at depth 8 |

## Compared with related structures

The four dynamic-array projects side by side (n elements):

| Property | Generic, recursive (this) | Generic, loops | String, recursive | String, loops |
| --- | --- | --- | --- | --- |
| Element types | any T | any T | String | String |
| Append | O(1) amortised; resize O(n) stack | O(1) amortised | O(1) amortised; resize O(n) stack | O(1) amortised |
| Insert / delete at front | O(n), O(n) stack | O(n), O(1) extra | O(n), O(n) stack | O(n), O(1) extra |
| Linear search | equals, O(n) stack | equals, O(1) extra | equals, O(n) stack | equals, O(1) extra |
| A million appends | StackOverflowError | fine | StackOverflowError | fine |

## The verdict

A learning exercise that joins generics and recursion; for real lists use `ArrayList<E>` or the loop version, because the recursive resize overflows on large data.

## How to recognise it in code you did not write

- `class X<T>` with `(T[]) new Object[n]` and private methods that call themselves.
- `copy(i + 1, newArr)` with `if (i == size) return;`.
- `arr[i].equals(key)` inside a recursive search.

## Where you have already met this

- `dynamic-array-v3`: the same class with loops; Java's `ArrayList<E>`.
- `dynamic-array-v2`: the same recursions, for strings only.
- `StackOverflowError` from a method that called itself too deeply.
