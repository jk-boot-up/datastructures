# Dynamic Array, Explained

## In one sentence

A dynamic array is an ordinary array with spare places, which it swaps for one twice as big and copies across whenever it runs out of room, so adding at the end costs one step on average.

## The picture

![size 5, capacity 8: five songs in use and three spare places, dashed](images/structure.png)

*size 5, capacity 8: five songs in use and three spare places, dashed*

## The everyday idea

Think of a family moving house. They buy a house with a few spare bedrooms. Each new child takes a spare room, and nothing else changes. When every room is full, they move to a house twice the size, carrying every belonging across in one big move. Moving is hard work, but because the new house is twice as big, it will be a long time before they have to move again. That is a dynamic array: cheap to add to almost every time, and an occasional big move.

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

**Four songs, and the array is full** A dynamic array has a plain array inside, and remembers two numbers. The size is how many songs there are. The capacity is how many would fit. The new playlist has a capacity of four. The first four songs go straight into the next free place, one step for each.

What the demo printed:

```
a new playlist: size 0, capacity 4
four songs: [Sunrise, Rainfall, Midnight, Harbour]
size 4, capacity 4: full
```

### Twice the room

![Four songs copied, one written](images/story-3-1.png)

**Four songs copied, one written** Now comes the fifth song, and there is no room. So a new array is made, twice as long, with eight places. The four songs are copied over one by one, the fifth is written behind them, and the old array is given back. That was five steps instead of one.

What the demo printed:

```
appending Lanterns: a new array of 8, 4 songs copied, 1 written
```

### Why twice as long?

![Room for two more](images/story-4-1.png)

**Room for two more** The next song is easy again: there is room, and nothing is copied. Why twice as long, and not just one place longer? With one more place, every single song would mean copying the whole list again. By doubling, each copy buys as many free places as there were songs. The longer the list, the rarer the copying.

What the demo printed:

```
appending Fireflies: capacity still 8, so nothing is copied
```

### Moving a song to the front

![Five songs move to make room](images/story-5-1.png)

**Five songs move to make room** Everything else works as in any array. To find Harbour, we look at one song after another, four in all. To move it to the front, it is taken out, and two songs close the gap. Then five songs make room at the front. Reading a song by its number is still one single step.

What the demo printed:

```
linear_search for Harbour: index 3, 4 comparisons
delete_at 3: 2 shifts left
insert_at 0: 5 shifts right
[Harbour, Sunrise, Rainfall, Midnight, Lanterns, Fireflies]
```

### Giving room back

![A quarter full: half as long](images/story-6-1.png)

**A quarter full: half as long** When songs are taken off, the array should not stay long for ever. When only a quarter of it is used, it is made half as long. Why not already at one half? Because then one song more and one song less could mean copying every time. And from an empty playlist, nothing can be taken: the program says so.

What the demo printed:

```
down to 2 songs in 8 places: only a quarter full, so the array halves to 4
delete_at_end on an empty playlist: underflow
```

### Adding a song

![O(1), spread over many songs](images/story-7-1.png)

**O(1), spread over many songs** What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but spread over all of them, each one is cheap.

What the demo printed:

```
append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
```

### Searching, and space

![Space O(n), at most about twice the songs](images/story-8-1.png)

**Space O(n), at most about twice the songs** Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n. Adding or taking out at the front moves every song, and at the end none. For space, the array may have twice as many places as songs, just after it has grown. To sum up: a dynamic array is an ordinary array that moves to a longer one before it is too late. Every programming language has one, and it is the list that you will use most.

What the demo printed:

```
search: best 1, average 513.0, worst 1025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1025 songs in 2048 places just after doubling: the most waste there is while growing
already in C: only the parts; malloc and realloc make room, and the rest is written by hand
```

## The operations in code

### Insertion at the end

```c
/** Insertion at the end: one write, after a resize when full. O(1) amortised, O(n) worst case. */
Status append(DynamicArray *a, const char *value) {
    if (a->size == a->capacity) {
        Status s = resize(a, new_capacity(a));
        if (s != STATUS_OK) {
            return s;
        }
    }
    a->arr[a->size] = value;
    a->size++;
    return STATUS_OK;
}
```

If `size == arr.length` the array is full, so it is replaced by a bigger one first; then the value goes into `arr[size]` and the size grows by one. Most appends are one write; the rare one that resizes costs O(n).

### Resize

```c
/** The capacity to grow to when full: double it, or (the costly way) one more place. */
static int new_capacity(const DynamicArray *a) {
    if (!a->doubling) {
        return a->capacity + 1;
    }
    return a->capacity == 0 ? 1 : a->capacity * 2;
}

/**
 * Replaces arr with a new array of new_capacity places, copying the elements across one by one,
 * then frees the old one. O(n). (realloc does the same job, and can sometimes grow in place; the
 * loop is written out here so the copying can be seen.)
 */
static Status resize(DynamicArray *a, int new_capacity) {
    const char **new_arr = malloc((size_t) (new_capacity > 0 ? new_capacity : 1) * sizeof(const char *));
    if (new_arr == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < a->size; i++) {
        new_arr[i] = a->arr[i];
    }
    free(a->arr);
    a->arr = new_arr;
    a->capacity = new_capacity;
    return STATUS_OK;
}
```

`new_capacity` doubles (or, for the measured comparison, appends one place). `resize` allocates the new array and copies the elements one by one; the old array becomes garbage. Because each resize doubles the room, the copies over n appends add up to less than 2n: O(1) amortised per append.

### Deletion at the end, and shrinking

```c
/** Deletion at the end: O(1), apart from the occasional shrink. */
Status delete_at_end(DynamicArray *a, const char **deleted) {
    if (a->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *deleted = a->arr[a->size - 1];
    a->size--;
    shrink_if_quarter_full(a);
    return STATUS_OK;
}

/** Halves the capacity when only a quarter is in use, so the next append cannot resize at once. */
static void shrink_if_quarter_full(DynamicArray *a) {
    if (a->doubling && a->size > 0 && a->size == a->capacity / 4) {
        resize(a, a->capacity / 2);
    }
}
```

When only a quarter of the array is in use, the capacity is halved. Halving at a quarter rather than at a half leaves room both ways, so appends and deletions alternating at the boundary cannot resize every time.

### Insertion at a position

```c
/** Insertion at pos: resize when full, shift arr[pos..size-1] right from the end, store. O(n - pos). */
Status insert_at(DynamicArray *a, int pos, const char *value) {
    if (pos < 0 || pos > a->size) {
        return STATUS_OUT_OF_RANGE;
    }
    if (a->size == a->capacity) {
        Status s = resize(a, new_capacity(a));
        if (s != STATUS_OK) {
            return s;
        }
    }
    for (int i = a->size - 1; i >= pos; i--) {
        a->arr[i + 1] = a->arr[i];
    }
    a->arr[pos] = value;
    a->size++;
    return STATUS_OK;
}
```

Resize first if full, then the same shift as a static array: from the end down to `pos`, so no element is overwritten before it has shifted.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | In the example |
| --- | --- | --- | --- | --- |
| Traverse | Visit arr[0] to arr[size-1] once | O(n) / O(n) / O(n) | O(1) | one read per element |
| Access `get(i)` | Return arr[i], by address calculation | O(1) / O(1) / O(1) | O(1) | 1 step |
| Update `update(i, x)` | Replace arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert at end `append(x)` | Store x at arr[size]; resize to double first when full | O(1) / O(1) amortised / O(n) when it resizes | O(1) amortised; O(n) for the new array during a resize | 1 write usually; 1,020 copies over 1,000 appends |
| Resize (inside append) | Allocate an array of twice the capacity and copy every element | O(n) / O(n) / O(n), but rare | O(n) | 4 copies at the 5th song, 8 at the 9th, 512 at the 513th |
| Insert `insert_at(pos, x)` | Shift arr[pos..size-1] right, store x | O(1) at the end / O(n) / O(n) at the front | O(1), plus a resize when full | 9 shifts to insert at the front of 9 songs |
| Delete at end `delete_at_end()` | Clear arr[size-1]; halve the capacity when a quarter full | O(1) / O(1) amortised / O(n) when it shrinks | O(1) amortised | 0 shifts; 1 resize going from 513 songs down to 256 |
| Delete `delete_at(pos)` | Shift arr[pos+1..size-1] left | O(1) at the end / O(n) / O(n) at the front | O(1) | 4 shifts to delete index 5 of 10 |
| Linear search | Compare each element with the key in turn | O(1) / O(n) / O(n) | O(1) | one comparison per element looked at |
| Shrink to fit | Resize to exactly size places | O(n) / O(n) / O(n) | O(n) | 9 copies for 9 songs |

## Compared with related structures

How a dynamic array compares with the structures it is usually weighed against (n elements):

| Operation | Dynamic array | Static array | Singly linked list |
| --- | --- | --- | --- |
| Access element i | O(1) | O(1) | O(n) |
| Insert at the end | O(1) amortised, O(n) on a resize | O(1), overflow when full | O(1) with a tail pointer |
| Insert or delete at the front | O(n) shifts | O(n) shifts | O(1) |
| Search (unsorted) | O(n) | O(n) | O(n) |
| Size | grows and shrinks by copying | fixed at creation | grows one node at a time |
| Extra memory | up to half the places spare after a resize | capacity - n places | one next pointer per node |
| Memory layout | consecutive | consecutive | scattered nodes |

## The verdict

Use a dynamic array as your default sequence: fast reads by position, cheap appends at the end, and compact memory. In real C code it is usually written just like this, with `realloc`. Reach for something else when you work at the front or the middle a lot, or when no single operation may ever pause.

## How to recognise it in code you did not write

- A field array plus a `size` or `count` field that is smaller than the array's length.
- `if (size == data.length) grow();` before storing a value.
- A new array of `length * 2` (or `length + length / 2`) and a copy loop.

## Where you have already met this

- `realloc` in C grows a block by copying it, exactly as a resize does.
- Java's `ArrayList` and C++'s `std::vector` are dynamic arrays.
- Python's `list` works the same way underneath.
