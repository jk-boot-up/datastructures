# Static Array, Explained

## In one sentence

A static array stores elements of one type in consecutive memory locations, so arr[i] is found in O(1) by base address + i x element size, while its capacity is fixed, insertion and deletion shift elements in O(n), and a full array overflows.

## The picture

![int arr[10] with n = 7: elements at indexes 0 to 6, three free places](images/structure.png)

*int arr[10] with n = 7: elements at indexes 0 to 6, three free places*

## The everyday idea

Picture a row of numbered lockers in a school corridor: locker 0, locker 1, locker 2, all the same size and all touching. If someone says "open locker 3", you do not search; you walk straight to it, because you know where locker 3 is. That is array access by index. To fit a new locker into the middle, every locker after it would have to move one place along, and the corridor has a fixed length: when it is full, there is no room for another.

## The story

### Seven separate variables

![One variable for each day](images/story-1-1.png)

**One variable for each day** A weather station writes down one temperature a day. At first, each day has a variable of its own. To find the hottest day, six comparisons must be written out by hand. For a month, there would be thirty one variables. That cannot be the way.

What the demo printed:

```
mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20
the hottest day needs 6 comparisons written out by hand: 25 C
and a month would need 31 variables
```

### One block of memory

![Seven readings, ten places](images/story-2-1.png)

**Seven readings, ten places** An array keeps all of them side by side, in one block of memory, under one name. This one has ten places, and seven are in use. The places are counted from zero, so Monday is number zero, and Thursday is number three.

What the demo printed:

```
[21, 23, 19, 25, 24, 22, 20]
capacity 10, n = 7, 40 bytes in one block
arr[3] is at base + 3 x 4 = base + 12: computed, not searched; 25 C
```

### Straight to Thursday

![Any place in one step](images/story-3-1.png)

**Any place in one step** How does the computer find Thursday? It does not search. All places have the same size, four bytes. So it takes the start of the block, and goes three times four bytes further. That is one small calculation, for the third place or for the millionth. This is the great strength of an array.

What the demo printed:

```
[21, 23, 19, 25, 24, 22, 20]
capacity 10, n = 7, 40 bytes in one block
arr[3] is at base + 3 x 4 = base + 12: computed, not searched; 25 C
```

### The hottest day

![Six comparisons for seven days](images/story-4-1.png)

**Six comparisons for seven days** Which day was the hottest? Nobody knows in advance, so every reading is looked at once, and the hottest so far is remembered. That takes six comparisons for seven days, and the answer is Thursday.

What the demo printed:

```
find_max: index 3, 25 C, after 6 comparisons
```

### One after another

![Linear search: five comparisons](images/story-5-1.png)

**Linear search: five comparisons** Now we look for a day with twenty four degrees. In a week that is in no special order, there is only one way: look at Monday, then Tuesday, and go on until it is found. Here it takes five comparisons. This is called linear search.

What the demo printed:

```
linear search: index 4 after 5 comparisons
```

### Half of it at a time

![Binary search: two comparisons](images/story-6-1.png)

**Binary search: two comparisons** If the readings are sorted from cold to hot, there is a faster way. Begin in the middle. Twenty two is too cold, so everything to the left is too cold as well, and half of the array is ruled out at once. The middle of the rest is twenty four, and we have it, after two comparisons. This is binary search. For a million readings, it needs only about twenty.

What the demo printed:

```
binary search: index 5 after 2 comparisons, because each one halves what is left
```

### Making room

![Five readings move to the right](images/story-7-1.png)

**Five readings move to the right** A reading was forgotten, and it belongs at place number two. But the readings stand shoulder to shoulder. So the last one moves one place to the right, then the one before it, and so on, until the place is free. Five readings move, for one that is added.

What the demo printed:

```
insert_at 2: 5 shifts: [21, 23, 18, 19, 25, 24, 22, 20]
delete_at 0: 7 shifts: [23, 18, 19, 25, 24, 22, 20]
reverse: 3 swaps, from the ends inward: [20, 22, 24, 25, 19, 18, 23]
```

### Closing a gap

![Seven readings move to the left](images/story-8-1.png)

**Seven readings move to the left** The first reading was wrong, and is taken out. An array has no holes, so all seven readings behind it move one place to the left. The nearer to the front we add or take out, the more has to move.

What the demo printed:

```
insert_at 2: 5 shifts: [21, 23, 18, 19, 25, 24, 22, 20]
delete_at 0: 7 shifts: [23, 18, 19, 25, 24, 22, 20]
reverse: 3 swaps, from the ends inward: [20, 22, 24, 25, 19, 18, 23]
```

### No room left

![The capacity never changes](images/story-9-1.png)

**The capacity never changes** Three more days come in, and all ten places are taken. The next reading has nowhere to go. The size of this array was chosen at the beginning, and it never changes. That is why it is called a static array. The program must say no, and it must not write past the end.

What the demo printed:

```
insert_at with 10 of 10 in use: overflow
a month needs a new array of 31, and 10 copies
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

**O(1) at the end, O(n) at the front** Adding at the end moves nothing, and adding at the front moves everything. On average, half of the readings move, so both adding and taking out are O of n. As for space, the array itself is all it needs, and the work on it takes only a few variables more. To sum up: an array reaches any place in one step, because its elements stand side by side. The price is that they have to move together, and that the block never grows.

What the demo printed:

```
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: O(1); the array itself is O(capacity)
already in C: the array itself, and qsort and bsearch in stdlib.h
```

## The operations in code

### Traversal

```c
/** Traversal: visits arr[0] to arr[n - 1] once, printing each. O(n) time, O(1) space. */
void traverse(const StaticArray *a) {
    printf("[");
    for (int i = 0; i < a->n; i++) {
        printf(i > 0 ? ", %d" : "%d", a->arr[i]);
    }
    printf("]\n");
}
```

One loop from 0 to n - 1: every element is visited exactly once, so traversal is O(n) time and O(1) space.

### Insertion at a position

```c
/**
 * Insertion at position pos (0 <= pos <= n): shift arr[pos..n-1] one place right, starting from
 * the end, then store the value. n - pos shifts.
 */
Status insert_at(StaticArray *a, int pos, int value) {
    if (a->n == a->capacity) {
        return STATUS_OVERFLOW;
    }
    if (pos < 0 || pos > a->n) {
        return STATUS_OUT_OF_RANGE;
    }
    for (int i = a->n - 1; i >= pos; i--) {
        a->arr[i + 1] = a->arr[i];
    }
    a->arr[pos] = value;
    a->n++;
    return STATUS_OK;
}
```

The loop runs from the last element down to `pos`, so each element moves into the empty place to its right; running it from `pos` upwards would overwrite elements before they are moved. The number of shifts is n - pos: the whole array for pos = 0, nothing for pos = n.

### Deletion at a position

```c
/** Deletion at position pos (0 <= pos < n): shift arr[pos+1..n-1] one place left. n - pos - 1 shifts. */
Status delete_at(StaticArray *a, int pos, int *deleted) {
    if (a->n == 0) {
        return STATUS_UNDERFLOW;
    }
    if (pos < 0 || pos >= a->n) {
        return STATUS_OUT_OF_RANGE;
    }
    *deleted = a->arr[pos];
    for (int i = pos; i < a->n - 1; i++) {
        a->arr[i] = a->arr[i + 1];
    }
    a->n--;
    return STATUS_OK;
}
```

The mirror image of insertion: the loop runs upwards from `pos`, each element moving into the place to its left, n - pos - 1 shifts.

### Linear search

```c
/** Linear search: the index of the first element equal to key, or -1. O(n), O(1) space. */
int linear_search(const StaticArray *a, int key) {
    for (int i = 0; i < a->n; i++) {
        if (a->arr[i] == key) {
            return i;
        }
    }
    return -1;
}
```

Compare with each element in turn and stop at the first match: 1 comparison in the best case, n in the worst, and n when the key is absent.

### Binary search

```c
/**
 * Binary search, for an array sorted in ascending order: compare with the middle element and
 * discard the half that cannot hold key. O(log n) comparisons, O(1) space.
 */
int binary_search(const StaticArray *a, int key) {
    int low = 0;
    int high = a->n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;     /* not (low + high) / 2, which can overflow */
        if (a->arr[mid] == key) {
            return mid;
        } else if (a->arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
```

Only for a sorted array. Each comparison with the middle element discards half of the remaining range, so at most about log2(n) + 1 comparisons: 20 for a million elements. `mid` is computed as `low + (high - low) / 2`, because `(low + high) / 2` can overflow when both are large.

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | In the example |
| --- | --- | --- | --- | --- |
| Traverse | Visit arr[0] to arr[n-1] once | O(n) / O(n) / O(n) | O(1) | 7 reads for the week |
| Access `get(i)` | Return arr[i], by address calculation | O(1) / O(1) / O(1) | O(1) | 1 step, for any i and any n |
| Update `update(i, x)` | Replace arr[i] | O(1) / O(1) / O(1) | O(1) | 1 step |
| Insert `insert_at(pos, x)` | Shift arr[pos..n-1] right, store x | O(1) at the end / O(n) / O(n) at the front | O(1) | 5 shifts to insert at index 2 of 7 |
| Delete `delete_at(pos)` | Shift arr[pos+1..n-1] left | O(1) at the end / O(n) / O(n) at the front | O(1) | 7 shifts to delete index 0 of 8 |
| Linear search | Compare with each element in turn | O(1) / O(n) / O(n) | O(1) | 5 comparisons to find 24; 7 to learn 30 is absent |
| Binary search (sorted) | Compare with the middle, discard half, repeat | O(1) / O(log n) / O(log n) | O(1) | 3 comparisons on the sorted week; 20 on 1,000,000 |
| Find maximum | Compare each element with the largest so far | O(n) / O(n) / O(n) | O(1) | n - 1 comparisons |
| Reverse | Swap arr[i] and arr[n-1-i] moving inward | O(n) / O(n) / O(n) | O(1) | n / 2 swaps |
| Grow | Impossible in place: allocate a bigger array and copy | O(n) / O(n) / O(n) | O(n) | 7 copies to grow the week to 31 places |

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

## The verdict

Use a static array when the number of elements is known and access by index matters: it is the fastest and smallest structure there is, and binary search makes sorted data quick to search. When the size changes, use a dynamic array; when you insert and delete at the front often, a linked list; when you look things up by key, a hash table.

## How to recognise it in code you did not write

- `int arr[MAX];` (or a block from `malloc`) with a separate count `n` of elements in use.
- Loops `for (int i = n - 1; i >= pos; i--) arr[i + 1] = arr[i];` (insertion) and the mirror loop (deletion).
- `low`, `high` and `mid` variables: binary search.

## Where you have already met this

- `char *argv[]` in every C `main` function.
- Pixels of an image, the squares of a chess board, the days of a month.
- Inside C's `ArrayList`, `HashMap` and `ArrayDeque`, which all store their data in arrays.
