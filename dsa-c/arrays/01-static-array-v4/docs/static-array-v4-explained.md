# Static Array (Generic, Recursive), Explained

## In one sentence

The generic recursive static array holds any type as bytes with an element size, compares through comparison functions, and writes each operation as one element's work plus a call on the rest; the time is unchanged and the extra space is the recursion depth.

## The picture

![linear_search for "Thu": one call per element, each asking the comparison function](images/structure.png)

*linear_search for "Thu": one call per element, each asking the comparison function*

## The everyday idea

Picture a queue of seven helpers, each standing by one box. You hand the first helper a card describing what you are looking for, and a rule for comparing a box with the card. If the helper's box does not match, the helper passes the card and the rule to the next helper, and waits. The boxes could hold anything; the rule is what knows how to compare them. When someone finds a match, or the queue runs out, the answer travels back to you.

## The story

### Two arrays that must agree

![Two arrays, and only our memory keeps them together](images/story-1-1.png)

**Two arrays, and only our memory keeps them together** An array keeps many values side by side, in one block of memory. A weather station has a week of temperatures in one array, and the names of the days in another. That works, until somebody sorts one array and forgets the other. Then every day has the wrong temperature, and nothing warns us.

What the demo printed:

```
temperatures: [21, 23, 19, 25, 24, 22, 20]
days, in a second array: [Mon, Tue, Wed, Thu, Fri, Sat, Sun]
sort or shorten one and forget the other, and every day has the wrong temperature
one array type holds both: it is told only the size of an element, 4 bytes and 8 bytes
```

### One array of whole readings

![Day and temperature are one element](images/story-2-1.png)

**Day and temperature are one element** It is better to keep the day and the temperature together, as one reading. For that, the array must be able to hold any type, not only numbers. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful. Everything else about the array stays the same.

What the demo printed:

```
[Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
each reading is 12 bytes, so reading 3 starts at data + 3 x 12 = data + 36: 1 step
void * is never checked: inserting an int here would compile, and store nonsense
```

### The hottest day

![Six comparisons for seven days](images/story-3-1.png)

**Six comparisons for seven days** Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday. Only the way of comparing two readings belongs to the reading; the search is the same for every type.

What the demo printed:

```
find_max: index 3, Thu 25 C, after 6 comparisons
"hottest" is decided by compare_reading, which is handed to find_max; qsort works the same way
```

### One after another

![Linear search: five comparisons](images/story-4-1.png)

**Linear search: five comparisons** Now we look for a day with twenty four degrees. In a week that is in no special order, there is only one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This is called linear search.

What the demo printed:

```
linear search: index 4 after 5 comparisons
```

### Half of it at a time

![Binary search: two comparisons](images/story-5-1.png)

**Binary search: two comparisons** If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a million readings, it needs only about twenty.

What the demo printed:

```
binary search: index 5 after 2 comparisons, because each one halves what is left
```

### Making room

![Five readings move to the right](images/story-6-1.png)

**Five readings move to the right** A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to shoulder. So the last one moves one place to the right, then the one before it, and so on, until the place is free. Five readings move, for one that is added.

What the demo printed:

```
insert_at 2: 5 shifts, one call each: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
delete_at 0: 7 shifts, one call each: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse: 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### Closing a gap

![Seven readings move to the left](images/story-7-1.png)

**Seven readings move to the left** The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

What the demo printed:

```
insert_at 2: 5 shifts, one call each: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
delete_at 0: 7 shifts, one call each: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]
reverse: 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]
```

### No room left

![The capacity never changes](images/story-8-1.png)

**The capacity never changes** Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of this array was chosen at the beginning, and it never changes. That is why it is called a static array. The program must say no, and it must not write past the end.

What the demo printed:

```
insert_at with 10 of 10 in use: overflow
```

### A million readings

![Halving keeps the stack of calls small](images/story-9-1.png)

**Halving keeps the stack of calls small** Every loop can be written as a function that calls itself. But is it wise? Each call that waits needs a little memory, on a part of the memory called the call stack. That part is not large. With a million elements it is full, and the program is stopped. Binary search is different. A million can be halved only about twenty times, so only twenty calls wait. Recursion is fine when the calls are few, and long arrays are walked with loops.

What the demo printed:

```
binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times
linear search: the call stack overflowed and the operating system stopped the process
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
already in C: qsort and bsearch take exactly this: a block, an element size and a compare function
```

## The operations in code

### Linear search with a comparison function

```c
/** Linear search, recursively. O(n) time and stack. */
int linear_search(const GenericArray *a, const void *key, CompareFn compare) {
    return linear_search_from(a, key, compare, 0);
}

/** Does element i compare equal to key? If not, search from i + 1. */
static int linear_search_from(const GenericArray *a, const void *key, CompareFn compare, int i) {
    if (i == a->n) {
        return -1;                  /* base case: searched everything */
    }
    if (compare(element_at(a, i), key) == 0) {
        return i;                   /* base case: found */
    }
    return linear_search_from(a, key, compare, i + 1);
}
```

Two base cases: no elements left (-1), and a match, found by `compare(...) == 0`. Otherwise the call passes the rest of the array, `i + 1`, to the next call. One frame per element examined.

### Binary search

```c
/** Binary search on an array sorted by compare, recursively. O(log n) time and stack. */
int binary_search(const GenericArray *a, const void *key, CompareFn compare) {
    return binary_search_range(a, key, compare, 0, a->n - 1);
}

/** Compare with the middle of the range, then search only the half that can hold key. */
static int binary_search_range(const GenericArray *a, const void *key, CompareFn compare, int low, int high) {
    if (low > high) {
        return -1;                  /* base case: the range is empty */
    }
    int mid = low + (high - low) / 2;
    int c = compare(element_at(a, mid), key);
    if (c == 0) {
        return mid;
    } else if (c < 0) {
        return binary_search_range(a, key, compare, mid + 1, high);
    } else {
        return binary_search_range(a, key, compare, low, mid - 1);
    }
}
```

The comparison function's sign decides the half. The base case is an empty range. Each call halves the range, so the depth is at most about log2(n) + 1: 3 for 7 names, 20 for a million.

### Find maximum

```c
/** The index of the largest element by compare, compared on the way back up. O(n) time and stack. */
int find_max(const GenericArray *a, CompareFn compare) {
    return a->n == 0 ? -1 : find_max_from(a, compare, 0);
}

/** The index of the larger of element i and the largest of the rest. */
static int find_max_from(const GenericArray *a, CompareFn compare, int i) {
    if (i == a->n - 1) {
        return i;                   /* base case: one element is its own maximum */
    }
    int rest_max = find_max_from(a, compare, i + 1);
    return compare(element_at(a, i), element_at(a, rest_max)) >= 0 ? i : rest_max;
}
```

The base case is the last element. Every other call first finds the maximum of the rest, then compares it with its own element on the way back up. The comparison function decides the order: temperature for readings, alphabetical for names.

### Insertion

```c
/** Insertion at pos: shift recursively from the last element, then copy elem in. O(n - pos) time and stack. */
Status insert_at(GenericArray *a, int pos, const void *elem) {
    if (a->n == a->capacity) {
        return STATUS_OVERFLOW;
    }
    if (pos < 0 || pos > a->n) {
        return STATUS_OUT_OF_RANGE;
    }
    shift_right(a, a->n - 1, pos);
    memcpy(element_at(a, pos), elem, a->elem_size);
    a->n++;
    return STATUS_OK;
}

/** Moves element i one place right, then shifts the elements before it, down to pos. */
static void shift_right(GenericArray *a, int i, int pos) {
    if (i < pos) {                  /* base case: every element from pos onwards has moved */
        return;
    }
    memcpy(element_at(a, i + 1), element_at(a, i), a->elem_size);
    shift_right(a, i - 1, pos);
}
```

`shift_right` copies element i one place right with `memcpy` and recurses on `i - 1`, starting at the last element, so nothing is overwritten before it has moved.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space (call stack) | Same operation as a loop | In the example |
| --- | --- | --- | --- | --- | --- |
| Traverse | Print element i, then traverse from i + 1 | O(n) / O(n) / O(n) | O(n) | O(1) | depth 7, for each type |
| Access `get` / `update` | One address calculation and a memcpy (not recursive) | O(1) / O(1) / O(1) | O(1) | O(1) | 1 step |
| Insert `insert_at` | shift_right from the last element down to pos, then memcpy in | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 5 shifts at depth 5 |
| Delete `delete_at` | memcpy the element out, then shift_left from pos | O(1) at the end / O(n) / O(n) at the front | O(n - pos) | O(1) | 7 shifts at depth 7 |
| Linear search | compare(element i, key) == 0? If not, search from i + 1 | O(1) / O(n) / O(n) | O(n) | O(1) | 4 comparisons at depth 4 to find "Thu" |
| Binary search (sorted) | compare with the middle, search one half | O(1) / O(log n) / O(log n) | O(log n) | O(1) | 3 calls for "Thu"; 20 on 1,000,000 |
| Find maximum | compare element i with the maximum of the rest | O(n) / O(n) / O(n) | O(n) | O(1) | 6 comparisons at depth 6 |
| Reverse | Swap the ends byte by byte, reverse the middle | O(n) / O(n) / O(n) | O(n / 2) | O(1) | 3 swaps at depth 3 |

## Compared with related structures

The four static-array projects side by side (n elements):

| Property | Generic, recursive (this) | Generic, loops | int, recursive | int, loops |
| --- | --- | --- | --- | --- |
| Element types | any, by elem_size | any, by elem_size | int | int |
| Compares with | a comparison function | a comparison function | ==, < | ==, < |
| Traverse, linear search | O(n) time, O(n) stack | O(n) time, O(1) space | O(n) time, O(n) stack | O(n) time, O(1) space |
| Binary search | O(log n) time and stack | O(log n) time, O(1) space | O(log n) time and stack | O(log n) time, O(1) space |
| Type checked by the compiler | no | no | yes | yes |
| A million elements | linear recursion overflows | fine | linear recursion overflows | fine |

## The verdict

This is the shape of generic recursive C code for trees and heaps. On arrays, keep recursion for logarithmic depth such as binary search, and use loops for linear passes over large data.

## How to recognise it in code you did not write

- A `static` helper that calls itself with `i + 1` and a `CompareFn` parameter.
- `compare(element_at(a, i), key) == 0` inside a recursive function.
- A base case such as `if (i == a->n) return -1;` at the top.

## Where you have already met this

- `qsort` and `bsearch` in `<stdlib.h>`: a block, an element size and a comparison function.
- Recursive functions in textbooks, such as a recursive binary search.
- A program stopped by `SIGSEGV` after a function called itself too deeply.
