# Dynamic Array (Generic), Explained

## In one sentence

A generic dynamic array in C is a growable byte block with an element size: it doubles when full by copying every element's bytes, halves when a quarter full, and compares through a function pointer.

## The picture

![A GenericDynamicArray of Songs: 20 bytes each, size 5, capacity 8](images/structure.png)

*A GenericDynamicArray of Songs: 20 bytes each, size 5, capacity 8*

## The everyday idea

Picture moving house with boxes: the removals firm does not need to know what is in the boxes, only that every box is the same size, 20 centimetres, say. When the van is full, the firm brings one twice as big and carries every box across. To find "the box with the Echoes record", the firm asks you, the person who knows what is inside, to check each box.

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
[Harbour (3:19), Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Lanterns (3:21), Fireflies (3:08)]
```

### Giving room back

![A quarter full: half as long](images/story-6-1.png)

**A quarter full: half as long** When songs are taken off, the array should not stay long for ever. When only a quarter of it is used, it is made half as long. Why not already at one half? Because then one song more and one song less could mean copying every time. And from an empty playlist, nothing can be taken: the program says so.

What the demo printed:

```
down to 2 songs in 8 places: only a quarter full, so the array halves to 4
delete_at_end on an empty playlist: underflow
```

### Songs, numbers, anything

![Written once, used for any type](images/story-7-1.png)

**Written once, used for any type** The array does not care what it holds. Here it keeps whole songs, and in the next moment plain numbers, the lengths in seconds. The growing and the copying are the same. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

What the demo printed:

```
the same array for lengths in seconds: [180, 215, 242]
a song is 20 bytes and a length 4: the size is all the array knows about its elements
```

### Adding a song

![O(1), spread over many songs](images/story-8-1.png)

**O(1), spread over many songs** What does it cost to add a song? The demo adds one thousand and twenty five. Nearly always it is one step. At worst it is one thousand and twenty five, when everything is copied. But that is so rare that the average is only three steps. So adding at the end is called O of one, amortised: a single one may be slow, but spread over all of them, each one is cheap.

What the demo printed:

```
append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
```

### Searching, and space

![Space O(n), at most about twice the songs](images/story-9-1.png)

**Space O(n), at most about twice the songs** Searching looks at one song at best, at half of them on average, and at all of them at worst: O of n. Adding or taking out at the front moves every song, and at the end none. For space, the array may have twice as many places as songs, just after it has grown. To sum up: a dynamic array is an ordinary array that moves to a longer one before it is too late. Every programming language has one, and it is the list that you will use most.

What the demo printed:

```
search: best 1, average 513.0, worst 1025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1025 songs in 2048 places just after doubling: the most waste there is while growing
already in C: only the parts; malloc and realloc make room, and the rest is written by hand
```

## The operations in code

### Resize: copying bytes

```c
/** A new block of new_capacity elements; the bytes of every element copied; the old block freed. O(n). */
static Status resize(GenericDynamicArray *a, int new_capacity) {
    unsigned char *new_data = malloc((size_t) (new_capacity > 0 ? new_capacity : 1) * a->elem_size);
    if (new_data == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < a->size; i++) {
        memcpy(new_data + (size_t) i * a->elem_size, element_at(a, i), a->elem_size);
    }
    free(a->data);
    a->data = new_data;
    a->capacity = new_capacity;
    return STATUS_OK;
}
```

A new block of `new_capacity x elem_size` bytes, each element's bytes copied with `memcpy`, and the old block freed. The array never knows whether it is copying songs, numbers or pointers.

### Insertion at the end

```c
/** Insertion at the end: copy elem into place size, doubling first when full. O(1) amortised. */
Status append(GenericDynamicArray *a, const void *elem) {
    if (a->size == a->capacity) {
        Status s = resize(a, a->capacity == 0 ? 1 : a->capacity * 2);
        if (s != STATUS_OK) {
            return s;
        }
    }
    memcpy(element_at(a, a->size), elem, a->elem_size);
    a->size++;
    return STATUS_OK;
}
```

If `size == capacity` the block is full, so it is replaced by one twice as big first; then `elem_size` bytes are copied into place `size`. Most appends are one `memcpy`; the rare one that resizes costs O(n).

### Linear search with a comparison function

```c
/** Linear search: the first index whose element compares equal to key, or -1. O(n). */
int linear_search(const GenericDynamicArray *a, const void *key, CompareFn compare) {
    for (int i = 0; i < a->size; i++) {
        if (compare(element_at(a, i), key) == 0) {
            return i;
        }
    }
    return -1;
}
```

`compare(element_at(a, i), key) == 0` asks the function passed in whether two elements are equal. `compare_song` compares the title with `strcmp` and then the length, so a song of the same title but a different length is a different song.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | In the example |
| --- | --- | --- | --- | --- |
| Traverse | Print each element with a print function | O(n) / O(n) / O(n) | O(1) | one call per element |
| Access / update | memcpy elem_size bytes at data + i x elem_size | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert at end `append` | memcpy into place size; double first when full | O(1) / O(1) amortised / O(n) when it resizes | O(1) amortised; O(n) for the new block during a resize | 1,020 elements copied over 1,000 appends |
| Resize (inside append) | A new block of twice the capacity, every element's bytes copied | O(n) / O(n) / O(n), but rare | O(n) | 4 songs, 80 bytes, at the 5th song |
| Insert `insert_at` | Shift elements pos..size-1 right, memcpy the new one in | O(1) at the end / O(n) / O(n) at the front | O(1), plus a resize when full | 9 shifts at the front of 9 songs |
| Delete at end `delete_at_end` | Copy the last element out; halve when a quarter full | O(1) / O(1) amortised / O(n) when it shrinks | O(1) amortised | 0 shifts |
| Delete `delete_at` | Copy the element out, shift the later ones left | O(1) at the end / O(n) / O(n) at the front | O(1) | 4 shifts to delete index 5 of 10 |
| Linear search | compare(element i, key) for each i in turn | O(1) / O(n) / O(n) | O(1) | 7 comparisons to find Echoes |
| Shrink to fit | Resize to exactly size places | O(n) / O(n) / O(n) | O(n) | 8 songs copied |

## Compared with related structures

The generic dynamic array against its neighbours (n elements):

| Property | Generic dynamic array | Dynamic array of char * | Generic static array |
| --- | --- | --- | --- |
| Element types | any, given its size | char * only | any, given its size |
| Access element i | O(1) | O(1) | O(1) |
| Append | O(1) amortised | O(1) amortised | overflow when full |
| Insert or delete at the front | O(n) shifts | O(n) shifts | O(n) shifts |
| Moves elements with | memcpy of elem_size bytes | pointer assignment | memcpy |
| Type checked by the compiler | no: void * | yes | no: void * |

## The verdict

This is how C code builds growable containers for any type; use it when several types need the same structure, and the typed version when only one does.

## How to recognise it in code you did not write

- A struct with `unsigned char *data`, `size_t elem_size`, `size` and `capacity`.
- `memcpy(data + size * elem_size, elem, elem_size)` in an append.
- A resize that allocates, copies and frees, or calls `realloc`.

## Where you have already met this

- `realloc` growing a buffer in any C program.
- Java's `ArrayList<E>` and C++'s `std::vector<T>`, the typed equivalents in other languages.
