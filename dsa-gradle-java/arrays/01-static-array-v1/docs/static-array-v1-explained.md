# Static Array, Explained

## In one sentence

A static array keeps values of one type side by side in memory, so any of them can be reached in one step by its index; its size is fixed, inserting or deleting moves the values after it, and adding to a full array is an overflow.

## The picture

![int arr[10] with n = 7: elements at indexes 0 to 6, three free places](images/structure.png)

*int arr[10] with n = 7: elements at indexes 0 to 6, three free places*

## The everyday idea

Picture a row of numbered lockers in a school corridor: locker 0, locker 1, locker 2, all the same size and all touching. If someone says "open locker 3", you do not search; you walk straight to it, because you know where locker 3 is. That is array access by index. To fit a new locker into the middle, every locker after it would have to move one place along, and the corridor has a fixed length: when it is full, there is no room for another.

## The story

### A week in seven variables

The station's first week is stored in seven variables, `mon` to `sun`. It works, but nothing connects them: finding the hottest day means writing six comparisons one after another, and asking for "the temperature on day 3" needs a `switch` with a branch for each day. A second week would need seven more variables and all of this code again.

![Seven names and no index, so no loop can visit them](images/story-1-1.png)

**Seven names and no index, so no loop can visit them** Here is the station's first week. Seven temperatures, in seven separate variables, one for each day. Which day was the hottest? To answer that, we write six comparisons, one after another, by hand. What was the temperature on day number three? That needs a switch, with seven branches. The trouble is that nothing connects these variables. A loop cannot walk through them, and a second week would mean writing everything again. What we want is one name for the whole week, and a number for each day.

What the demo printed:

```
mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20
the hottest day, by hand: 6 comparisons written out one by one, answer 25 C
"day number 3" needs a switch with 7 branches: 25 C
```

### The same week in one array

`int[] arr = new int[10]` reserves ten consecutive `int` places, 40 bytes in one block; the week fills the first seven, so n = 7. One loop now finds the hottest day, for 7 readings or 7 million. The important property is the address calculation: every element is 4 bytes, so `arr[3]` is at base address + 3 x 4 = base + 12. The computer does not search for element 3; it calculates where it is. That is why `get(3)` takes one step, and why correcting Saturday with `update(5, 26)` takes one step too: access by index is O(1).

![Capacity 10, n = 7: indexes 0 to 6 in use, 7 to 9 free](images/story-2-1.png)

**Capacity 10, n = 7: indexes 0 to 6 in use, 7 to 9 free** That is exactly what an array gives us. We ask for ten places, side by side in memory, all under one name. The small numbers above the places are the indexes, and they start at zero. So Monday is at index zero, and Sunday is at index six. The number of places, ten, is the capacity. The number of readings stored, seven, is called n. The last three places, dashed, are free. Now one short loop finds the hottest day, and the same loop would work for a whole year.

![arr[3] is at base + 3 x 4 bytes: one calculation, no search](images/story-2-2.png)

**arr[3] is at base + 3 x 4 bytes: one calculation, no search** Now ask for Thursday, at index three. The computer does not look through Monday, Tuesday and Wednesday first. Every element takes four bytes, and they all touch. So it takes the base address, where element zero starts, and adds three times four. One calculation, and it is there. Element three million would take the same single step. A cost that stays the same, however many elements there are, is called order one.

![update(5, 26): straight to index 5, one write](images/story-2-3.png)

**update(5, 26): straight to index 5, one write** Changing a value is just as quick. The station finds that Saturday was really twenty six degrees, not twenty two. Saturday is at index five, so we go straight there and write the new value. One step, and nothing else moves.

What the demo printed:

```
traverse: [21, 23, 19, 25, 24, 22, 20]
capacity 10, n = 7, 40 bytes in one block
the hottest day, by one loop: index 3, 25 C, 6 comparisons
address of arr[3] = base + 3 x 4 = base + 12: computed, not searched
get(3) = 25 C (Thursday): 1 step
update(5, 26) corrects Saturday: 1 step
```

### Which day was 24 degrees?

So far every question gave an index. This one gives a value, and the array has no way to calculate where a value is. Linear search compares the key with `arr[0]`, `arr[1]` and so on: 24 is found at index 4, Friday, after 5 comparisons. For 30 degrees it must check all 7 before it can say that no day reached it. The work grows with the number of readings: O(n).

![Linear search: four misses, then index 4 matches after 5 comparisons](images/story-3-1.png)

**Linear search: four misses, then index 4 matches after 5 comparisons** So far, we always knew the index. But suppose the question is turned around. Which day was twenty four degrees? Now we have a value, and no index, so there is no address to calculate. We have to look. Monday, no. Tuesday, no. Wednesday, no. Thursday, no. Friday, yes. Five comparisons. This is linear search. And if we ask for thirty degrees, we must check all seven, only to learn that it never happened. The more readings there are, the longer it takes. That is order n.

What the demo printed:

```
linearSearch(24): index 4 (Friday) after 5 comparisons
linearSearch(30): -1 after 7 comparisons
```

### Searching a sorted copy

Seven comparisons is nothing, but a station with a million readings would feel it. If a copy of the readings is kept sorted, [19, 20, 21, 23, 24, 25, 26], one comparison with the middle element rules out half of them. 23 is too small, so the answer is to the right; 25 is too big, so it is to the left of that; 24 is the answer, after 3 comparisons. This is binary search, and it relies on the array's one-step access to jump to the middle each time. On a million sorted readings it needs 20 comparisons, where linear search needs a million to report a missing value. The price is that sorting loses the order of the days, which is why this is a separate copy.

![The middle is 23: too small, so 24 can only be to the right](images/story-4-1.png)

**The middle is 23: too small, so 24 can only be to the right** Can we search faster? We can, if we keep a second copy of the readings, sorted from coldest to hottest. We are still looking for twenty four. But this time, we begin in the middle. The middle reading is twenty three. That is too small. And because the copy is sorted, everything to its left is too small as well. One comparison, and half of the readings are ruled out.

![The middle of what is left is 25: too big, so look to its left](images/story-4-2.png)

**The middle of what is left is 25: too big, so look to its left** Three readings are left. The middle one is twenty five. That is too big, so we can rule out everything to its right.

![24 found after 3 comparisons; a million readings would need only 20](images/story-4-3.png)

**24 found after 3 comparisons; a million readings would need only 20** One reading is left, and it is twenty four. Three comparisons, instead of five. That saving looks small, so imagine a million readings. To learn that a value is missing, linear search makes a million comparisons. This one, binary search, needs only twenty. It works because an array can jump to any middle in one step. The price is that sorting loses the order of the days, so the station keeps its original list too.

What the demo printed:

```
sorted copy [19, 20, 21, 23, 24, 25, 26]: binarySearch(24) = index 4 after 3 comparisons
binarySearch on 1,000,000 sorted readings: 20 comparisons
linearSearch on 1,000,000: -1 after 1,000,000 comparisons, with O(1) extra space
```

### A reading that was left out

Back in the original list, a reading was missed: 18 degrees on Tuesday evening, which belongs straight after Tuesday, at index 2. The elements touch, so there is no gap to use; `arr[2]` to `arr[6]` must each move one place right. The shifting starts from the end, because starting at index 2 would overwrite Thursday's reading with Wednesday's before it had moved. Five shifts, one write, and n becomes 8. From here on an index is a place in the list of readings, no longer a day of the week.

![Making room: 5 readings each move one place right, the last one first](images/story-5-1.png)

**Making room: 5 readings each move one place right, the last one first** Back to that original list, because a reading was left out. On Tuesday evening it was eighteen degrees, and that belongs straight after Tuesday, at index two. But the readings all touch. There is no gap to put it in. So everything from index two onwards has to move one place to the right. We start with the last reading, and work backwards. If we started at index two, each reading would be written over the next one, and the data would be lost.

![18 goes in at index 2: one insertion, 5 shifts, n = 8](images/story-5-2.png)

**18 goes in at index 2: one insertion, 5 shifts, n = 8** Now eighteen goes in, and n becomes eight. Writing it took one step. Making room for it took five. And from now on, an index is simply a place in the list of readings, not a day of the week.

What the demo printed:

```
insertAt(2, 18): 5 readings shifted right, n = 8
[21, 23, 18, 19, 25, 24, 26, 20]
```

### A reading that was wrong

Monday's thermometer was standing in the sun, so 21 has to go. Removing `arr[0]` leaves a gap at the very front, and the array keeps its elements side by side, so all seven later readings move one place left. This time the shifting starts next to the gap. The nearer the front, the more there is to move: the front is the worst case, O(n), and the end is the best, with no shifts at all.

![deleteAt(0): all 7 later readings move left to close the gap](images/story-6-1.png)

**deleteAt(0): all 7 later readings move left to close the gap** Another problem turns up. On Monday, the thermometer was standing in the sun, so that reading is wrong, and has to go. Monday is at the very front. When it is removed, all seven readings after it move one place left, to close the gap. So the nearer the front we insert or delete, the more has to move. At the front, that is every reading, which is order n. At the end, nothing moves at all.

What the demo printed:

```
deleteAt(0) removed 21: 7 readings shifted left, n = 7
[23, 18, 19, 25, 24, 26, 20]
```

### No room left

A new week begins, and 27, 28 and 29 are added at the end, one step each with no shifts. Now n = 10, the capacity. The next reading, 30, is refused with an **overflow**. The array cannot simply take the next place in memory, because something else may already be using it. Reading `get(10)` is refused as well: only indexes 0 to n - 1 hold elements.

![n = 10 = capacity: there is no eleventh place, so 30 is an overflow](images/story-7-1.png)

**n = 10 = capacity: there is no eleventh place, so 30 is an overflow** A new week begins, and it is getting warmer. Twenty seven, twenty eight and twenty nine go on the end, one step each. Then comes thirty. But n is now ten, the same as the capacity. The array is full. It cannot stretch into the next piece of memory, because something else may already be using it. So the reading is refused. This is called an overflow. And it is what the word static means. The capacity is fixed on the day the array is created.

What the demo printed:

```
27, 28 and 29 added at the end: 0 shifts, n = 10
insertAt(10, 30): overflow: the array is full (10 of 10)
get(10): Index 10 out of bounds for length 10
```

### Moving to a bigger array

The station decides to keep a whole month. The old array cannot grow, so a new one with 31 places is created and all ten readings are copied into it, one by one: 10 copies. Then 30 goes in at index 10 and n becomes 11. Copying every element is O(n) time, and for a moment both arrays exist, so it needs O(n) extra space. Java's own `int[]` is this structure, and `java.util.Arrays` provides `fill`, `copyOf` (the grow-by-copying above), `sort` and `binarySearch`. The dynamic array builds on this step by doing it automatically.

![A new array of 31 places, 10 copies, and then 30 fits](images/story-8-1.png)

**A new array of 31 places, 10 copies, and then 30 fits** So how does the station keep a whole month? It creates a second array, with thirty one places, and copies all ten readings across, one by one. Now thirty fits, at index ten, and the old array can be thrown away. It works, but it cost ten copies. With a million readings, it would cost a million. So before you create a static array, ask how many elements it will need to hold. If you know the answer, it is an excellent choice.

What the demo printed:

```
growing 10 to 31: a new array and 10 copies; capacity 31
insertAt(10, 30) now fits: n = 11
already in Java: int[] itself, and java.util.Arrays for fill, copyOf, sort, binarySearch
```

### Good days and bad days

The same operation did not always cost the same. Searching was quick when the value was near the start; inserting was cheap at the end and expensive at the front. So the demo takes a fresh week of 7 readings and tries every possibility: it searches for each reading, inserts at each position and deletes each element, and reports the cheapest, the average and the dearest. Reading by index is the exception: it takes one step every time.

![Best: 1 comparison. Average: 4. Worst: 7, the last reading or a missing one](images/story-9-1.png)

**Best: 1 comparison. Average: 4. Worst: 7, the last reading or a missing one** You may have noticed that the same job did not always cost the same. Take linear search, on a week of seven readings. If the value is at the front, we find it in one comparison. That is the best case. If it is at the very end, or not there at all, we need all seven. That is the worst case. And if it could be anywhere, then over many searches, we go about half way. For seven readings, that is four comparisons. That is the average case. Half of the list still grows as the list grows, so the average and the worst are both order n.

![Comparisons to find each reading: best 1, average 2.4, worst 3](images/story-9-2.png)

**Comparisons to find each reading: best 1, average 2.4, worst 3** Binary search has good and bad days too, but they are much closer together. The number under each reading is how many comparisons it takes to find it. The best case is the reading in the middle, found in one. The worst case is three. The average is a little over two. Even with a million readings, the worst case is only twenty. So the best is order one, and the average and the worst are order log n.

![Insert into 7 readings: best 0 shifts, average 3.5, worst 7](images/story-9-3.png)

**Insert into 7 readings: best 0 shifts, average 3.5, worst 7** For inserting and deleting, what matters is the position. At the end, nothing moves. That is the best case, order one. At the front, everything moves. That is the worst case, order n. On average, about half of the readings move, and that is order n as well. Reading by index has no bad days at all. It is one step, every time.

What the demo printed:

```
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
get: best 1, average 1.0, worst 1 step
```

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

## The operations, and what they cost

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

Use a static array when you know how many elements you will have and you mostly read them by index: nothing is faster or smaller. If the data is sorted, binary search makes it quick to search too. When the number of elements keeps changing, use a dynamic array; when you often insert or delete at the front, a linked list; when you look things up by a name or key, a hash table.

## How to recognise it in code you did not write

- `int[] arr = new int[MAX]` with a separate count `n` of elements in use.
- Loops `for (int i = n - 1; i >= pos; i--) arr[i + 1] = arr[i];` (insertion) and the mirror loop (deletion).
- `low`, `high` and `mid` variables: binary search.

## Where you have already met this

- `String[] args` in every Java `main` method.
- Pixels of an image, the squares of a chess board, the days of a month.
- Inside Java's `ArrayList`, `HashMap` and `ArrayDeque`, which all store their data in arrays.
