# Dynamic Array (Generic), Explained

## In one sentence

A generic dynamic array stores references to any type T on an Object[] cast to T[], doubles when full, halves when a quarter full, and finds elements with equals: Java's ArrayList, built by hand.

## The picture

![GenericDynamicArray<Song>: size 5, capacity 8; each place holds a reference to a Song](images/structure.png)

*GenericDynamicArray<Song>: size 5, capacity 8; each place holds a reference to a Song*

## The everyday idea

Picture moving house again, but instead of carrying the furniture, you carry a list of where each piece is stored in a warehouse. When the list runs out of lines, you copy it onto a sheet twice as long, one address at a time. The furniture never moves: only the addresses are copied. And the list does not care whether the addresses point at chairs, books or bicycles.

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
append(Lanterns): a new array of 8, 4 songs copied, 1 written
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
linearSearch(Harbour) = 3: 4 comparisons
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
GenericDynamicArray<Integer> for lengths in seconds: [180, 215]
appending a String to it does not compile; inside is an Object[], because Java cannot create new T[n]
search finds an equal Song, not only the same object, because it calls equals
```

### Adding a song

![O(1), spread over many songs](images/story-8-1.png)

**O(1), spread over many songs** What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but spread over all of them, each one is cheap.

What the demo printed:

```
append, 1,025 times: best 1, average 3.0, worst 1,025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
```

### Searching, and space

![Space O(n), at most about twice the songs](images/story-9-1.png)

**Space O(n), at most about twice the songs** Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n. Adding or taking out at the front moves every song, and at the end none. For space, the array may have twice as many places as songs, just after it has grown. To sum up: a dynamic array is an ordinary array that moves to a longer one before it is too late. Every programming language has one, and it is the list that you will use most.

What the demo printed:

```
search: best 1, average 513.0, worst 1,025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1,025 songs in 2,048 places just after doubling: the most waste there is while growing
already in Java: java.util.ArrayList
```

## The operations in code

### Creating a T[]

```java
/** Java cannot create "new T[n]" (T is erased at run time), so an Object[] is cast to T[]. */
@SuppressWarnings("unchecked")
private static <T> T[] newArray(int capacity) {
    return (T[]) new Object[capacity];
}
```

`new T[capacity]` does not compile, because Java erases `T` when it compiles. An `Object[]` can hold a reference of any type, and the cast is safe because the class only ever stores `T`. `ArrayList` does the same: it keeps an `Object[] elementData`.

### Resize: copying references

```java
/** Allocates a new array of {@code newCapacity} places and copies the references across. O(n). */
private void resize(int newCapacity) {
    T[] newArr = newArray(newCapacity);
    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
        steps.copy();
    }
    arr = newArr;
    resizes++;
}
```

The loop copies `arr[i]`, a reference, into the new array. The objects stay where they are, so after a resize every element is still the very same object.

### Deletion at a position

```java
/**
 * Deletion at {@code pos}: shift arr[pos+1..size-1] one place left. O(n - pos).
 *
 * @throws IllegalStateException "underflow" when the array is empty
 */
public T deleteAt(int pos) {
    if (isEmpty()) {
        throw new IllegalStateException("underflow: the array is empty");
    }
    checkIndex(pos);
    T deleted = arr[pos];
    for (int i = pos; i < size - 1; i++) {
        arr[i] = arr[i + 1];
        steps.shift();
    }
    arr[size - 1] = null;
    size--;
    shrinkIfQuarterFull();
    return deleted;
}
```

After the shift, the last place in use is set to `null`. With objects this matters: a leftover reference would keep the deleted song alive, and the garbage collector could never free it.

### Linear search with equals

```java
/** Linear search with {@code equals}: the first index holding an element equal to {@code key}, or -1. O(n). */
public int linearSearch(T key) {
    for (int i = 0; i < size; i++) {
        steps.compare();
        if (arr[i].equals(key)) {
            return i;
        }
    }
    return -1;
}
```

`arr[i].equals(key)` compares contents. A `Song` record's `equals` compares title and length, so a separately made song with the same fields is found.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Traverse | Visit arr[0] to arr[size-1] | O(n) / O(n) / O(n) | O(1) | one read per element |
| Access `get(i)` / `update(i, x)` | Read or replace the reference in arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert at end `append(x)` | Store x at arr[size]; double first when full | O(1) / O(1) amortised / O(n) when it resizes | O(1) amortised; O(n) for the new array during a resize | 1,020 references copied over 1,000 appends |
| Resize (inside append) | A new T[] of twice the capacity, references copied | O(n) / O(n) / O(n), but rare | O(n) | 4 references at the 5th song, 8 at the 9th |
| Insert `insertAt(pos, x)` | Shift arr[pos..size-1] right, store x | O(1) at the end / O(n) / O(n) at the front | O(1), plus a resize when full | 9 shifts at the front of 9 songs |
| Delete at end `deleteAtEnd()` | Clear arr[size-1]; halve when a quarter full | O(1) / O(1) amortised / O(n) when it shrinks | O(1) amortised | 0 shifts |
| Delete `deleteAt(pos)` | Shift arr[pos+1..size-1] left, clear the freed place | O(1) at the end / O(n) / O(n) at the front | O(1) | 4 shifts to delete index 5 of 10 |
| Linear search | arr[i].equals(key), for each i in turn | O(1) / O(n) / O(n) | O(1) | 7 comparisons to find Echoes |
| Shrink to fit | Resize to exactly size places | O(n) / O(n) / O(n) | O(n) | 8 references copied |

## Compared with related structures

The generic dynamic array against its neighbours (n elements):

| Property | Generic dynamic array | Dynamic array of String | Generic static array |
| --- | --- | --- | --- |
| Element types | any T | String only | any Comparable T |
| Access element i | O(1) | O(1) | O(1) |
| Append | O(1) amortised | O(1) amortised | overflow when full |
| Insert or delete at the front | O(n) shifts | O(n) shifts | O(n) shifts |
| A resize copies | references | references to strings | not possible: fixed capacity |
| Finds elements with | equals | equals | equals, and compareTo for binary search |
| Java's own | ArrayList<E> | ArrayList<String> | T[] |

## The verdict

This is the most used data structure in Java; in real code use `ArrayList<E>`, which is exactly this. Build it once by hand to understand what `add`, `remove` and `get` cost, and why a leftover reference is a memory leak.

## How to recognise it in code you did not write

- `(T[]) new Object[capacity]` in a generic class.
- `if (size == arr.length) resize(arr.length * 2);` before storing.
- `arr[--size] = null;` or `arr[size - 1] = null;` after a deletion.

## Where you have already met this

- `java.util.ArrayList<E>`, `List<E>` and `Vector<E>`.
- `StringBuilder`, which grows its character array the same way.
- C++'s `std::vector<T>` and Python's `list`.
