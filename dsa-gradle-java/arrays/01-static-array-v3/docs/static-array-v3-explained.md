# Static Array (Generic), Explained

## In one sentence

A generic static array is the static array written once with a type parameter T, storing references and comparing them with equals and compareTo, so one class holds any comparable type with the same O(1) access and O(n) shifting.

## The picture

![GenericStaticArray<Reading> with n = 7: each place holds a reference to a Reading object](images/structure.png)

*GenericStaticArray<Reading> with n = 7: each place holds a reference to a Reading object*

## The everyday idea

Picture the same row of numbered lockers, but now every locker holds a **label with an address** on it rather than the thing itself: the thing is kept somewhere else, and the label tells you where. The lockers do not care what the things are, parcels, books, bicycles, so the same row works for anything. When the manager says "this row is for books only", nobody may put a bicycle's label in it. To ask "is this the same book?" you compare the books, not the labels: two labels can point at two copies of the same book.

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
findMax() = index 3, Thu 25 C: 6 comparisons with compareTo
"hottest" comes from Reading.compareTo, which compares temperatures; the array only calls it
```

### One after another

![Linear search: five comparisons](images/story-4-1.png)

**Linear search: five comparisons** Now we look for a day with twenty four degrees. In a week that is in no special order, there is only one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This is called linear search.

What the demo printed:

```
linear search: index 4 after 5 comparisons with equals
```

### Half of it at a time

![Binary search: two comparisons](images/story-5-1.png)

**Binary search: two comparisons** If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a million readings, it needs only about twenty.

What the demo printed:

```
binary search in the sorted copy [19, 20, 21, 22, 23, 24, 25]: index 5 after 2 comparisons
```

### Making room

![Five readings move to the right](images/story-6-1.png)

**Five readings move to the right** A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to shoulder. So the last one moves one place to the right, then the one before it, and so on, until the place is free. Five readings move, for one that is added.

What the demo printed:

```
insertAt(2): 5 shifts: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
deleteAt(0): 7 shifts: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse(): 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### Closing a gap

![Seven readings move to the left](images/story-7-1.png)

**Seven readings move to the left** The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

What the demo printed:

```
insertAt(2): 5 shifts: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
deleteAt(0): 7 shifts: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse(): 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### No room left

![The capacity never changes](images/story-8-1.png)

**The capacity never changes** Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of this array was chosen at the beginning, and it never changes. That is why it is called a static array. The program must say no, and it must not write past the end.

What the demo printed:

```
insertAt on a full array: overflow: the array is full (10 of 10)
```

### Reading and searching

![O(n) against O(log n)](images/story-9-1.png)

**O(n) against O(log n)** Let us collect what everything costs. Reading or changing one place is one step, always. Linear search finds the first reading in one comparison, needs four on average, and seven at worst, one for each reading. So it grows with the array, and we write O of n. Binary search needs three at worst, and grows only with the logarithm, O of log n. But the array must be sorted.

What the demo printed:

```
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
get and update: 1 step in every case
```

### Adding, taking out, and space

![O(1) at the end, O(n) at the front](images/story-10-1.png)

**O(1) at the end, O(n) at the front** Adding at the end moves nothing, and adding at the front moves everything. On average, half of the readings move, so both adding and taking out are O of n. As for space, the array itself is all it needs, and the work on it takes only a few variables more. To sum up: an array reaches any place in one step, because its elements stand side by side. The price is that they have to move together, and that the block never grows.

What the demo printed:

```
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: O(1); the array itself is O(capacity)
already in Java: ArrayList<E> and Arrays.asList hold any type; a plain T[] is what they are built on
```

## The operations in code

### Creating the array

```java
/**
 * An empty array of the given capacity.
 *
 * @throws IllegalArgumentException if {@code capacity} is negative
 */
@SuppressWarnings("unchecked")
public GenericStaticArray(int capacity) {
    if (capacity < 0) {
        throw new IllegalArgumentException("capacity must not be negative: " + capacity);
    }
    // Java cannot create "new T[capacity]": T is erased when the program runs. Every T is a
    // Comparable, so an array of Comparable can hold them, and the cast is safe because only
    // T is ever stored.
    this.arr = (T[]) new Comparable[capacity];
}
```

`new T[capacity]` does not compile, because Java erases `T` when it compiles. Every `T` is a `Comparable`, so an array of `Comparable` can hold them, and the cast to `T[]` is safe because the class only ever stores `T`. This is the standard textbook way to build a generic array in Java.

### Linear search with equals

```java
/**
 * Linear search: the index of the first element equal to {@code key}, or -1. Uses
 * {@code equals}, which compares contents; {@code ==} would compare references. O(n), O(1) space.
 */
public int linearSearch(T key) {
    for (int i = 0; i < n; i++) {
        steps.compare();
        if (arr[i].equals(key)) {
            return i;
        }
    }
    return -1;
}
```

`arr[i].equals(key)` compares the contents of two objects. `arr[i] == key` would only be true for the very same object, so a search for `new String("Fri")` would fail although "Fri" is in the array.

### Binary search with compareTo

```java
/**
 * Binary search, for an array sorted in ascending order by {@code compareTo}: compare with the
 * middle element and discard the half that cannot hold {@code key}. O(log n), O(1) space.
 *
 * @return an index holding {@code key}, or -1
 */
public int binarySearch(T key) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;    // not (low + high) / 2, which can overflow
        steps.compare();
        int c = arr[mid].compareTo(key);     // negative: arr[mid] < key; zero: equal; positive: >
        if (c == 0) {
            return mid;
        } else if (c < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
```

`<` and `>` only work on numbers, so the generic version asks the element: `arr[mid].compareTo(key)` is negative, zero or positive. The halving, and the 20 comparisons for a million elements, are unchanged.

### Deletion

```java
/**
 * Deletion at position {@code pos} (0 &lt;= pos &lt; n): shifts {@code arr[pos+1..n-1]} one place
 * left, then clears the freed place. O(n - pos - 1) shifts.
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
    for (int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
        steps.shift();
    }
    arr[n - 1] = null;    // no reference left behind, so the object can be garbage-collected
    n--;
    return deleted;
}
```

The same shifts as the int version, plus one line: the place that falls out of use is set to `null`. Otherwise the array would keep a reference to the deleted object and Java could never free it.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Traverse | Visit arr[0] to arr[n-1] once | O(n) / O(n) / O(n) | O(1) | 7 reads for the week |
| Access `get(i)` | Return the reference in arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Update `update(i, x)` | Store a new reference in arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert `insertAt(pos, x)` | Shift arr[pos..n-1] right, store x | O(1) at the end / O(n) / O(n) at the front | O(1) | 5 shifts to insert a reading at index 2 of 7 |
| Delete `deleteAt(pos)` | Shift arr[pos+1..n-1] left, set the freed place to null | O(1) at the end / O(n) / O(n) at the front | O(1) | 7 shifts to delete index 0 of 8 |
| Linear search | Compare with each element using equals | O(1) / O(n) / O(n) | O(1) | 5 comparisons to find 24 |
| Binary search (sorted) | compareTo with the middle, discard half, repeat | O(1) / O(log n) / O(log n) | O(1) | 3 comparisons for 24, and 3 for "Thu" |
| Find maximum | compareTo each element with the largest so far | O(n) / O(n) / O(n) | O(1) | 6 comparisons for 7 readings |
| Reverse | Swap the references in arr[i] and arr[n-1-i] moving inward | O(n) / O(n) / O(n) | O(1) | 3 swaps for 7 elements |
| Grow `copyWithCapacity(m)` | A new array; the references copied, not the objects | O(n) / O(n) / O(n) | O(n) | 7 references copied |

## Compared with related structures

The generic static array against the int-only static array and the generic dynamic array (n elements):

| Property | Generic static array | Static array of int | Generic dynamic array |
| --- | --- | --- | --- |
| Element types | any T that is Comparable | int only | any T |
| What each place stores | a reference to an object | the value itself | a reference to an object |
| Access element i | O(1), then follow the reference | O(1) | O(1) |
| Insert or delete at the front | O(n) shifts | O(n) shifts | O(n) shifts |
| Equality and order | equals, compareTo | ==, < | equals, compareTo |
| Size | fixed at creation | fixed at creation | grows by copying |
| Memory per element | a reference plus the object | 4 bytes | a reference plus the object, plus spare places |

## The verdict

Write data structures generically whenever they may hold more than one type; that is how every Java collection is written. Keep a primitive array such as `int[]` for large amounts of plain numbers, where references and separate objects would cost memory and time.

## How to recognise it in code you did not write

- A class header with angle brackets: `class GenericStaticArray<T extends Comparable<T>>`.
- `(T[]) new Comparable[capacity]` or `(T[]) new Object[capacity]` in a constructor.
- `equals` and `compareTo` where the int version had `==` and `<`.

## Where you have already met this

- `ArrayList<String>`, `HashMap<String, Integer>` and every other Java collection.
- `Comparable<T>`, implemented by `String`, `Integer`, `LocalDate` and many more.
- Templates in C++ and generics in C# and TypeScript.
