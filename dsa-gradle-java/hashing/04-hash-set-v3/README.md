# Hash Set in Java

**A guest list that answers one question at once, is this name in, and never holds a name twice.**

![Hash Set](docs/images/structure.svg)

A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.

An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks along the chain first, which is why an element is never in the set twice. The buckets are doubled when there are more than 3 elements for every 4 of them, so the chains stay short.

## The example

The guest list at a party door: in or not. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A queue at the door | 1,000 names on paper, and each guest waits while the list is read: 500.5 names on average |
| Is this name in? | the family's list: {Dan, Ann, Ben, Cat} |
| Never in twice | add(Ann) = false, because Ann is in already, and there are still 4 names |
| Two lists, one party | family: {Ann, Ben, Eve, Cat} |
| Any element with a hash code | GenericChainedHashSet&lt;Guest> holds 2 guests called Ann, from different streets |
| Good days and bad days | 1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-set-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the element in the set? Best and average O(1), worst O(n). |
| `add` | Puts the element in. Average O(1), worst O(n). |
| `remove` | Takes the element out. Average O(1), worst O(n). |
| `union` | Union: everything that is in this set, the other, or both. O(n + m) on average. |
| `intersection` | Intersection: only what is in both. O(n) on average: one look in the other set for each element here. |
| `grow` | Doubles the buckets and puts every node in the bucket it now belongs in. O(n). |

The demo measures it, and prints:

```text
1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons
1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons
1,024 names chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons
contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average
space: O(n), one node for each name
```

## The operations in code

### `contains`

```java
/** Is the element in the set? Best and average O(1), worst O(n). */
public boolean contains(T element) {
    for (Node<T> node = buckets[bucketOf(element)]; node != null; node = node.next) {
        steps.compare();
        if (node.element.equals(element)) {
            return true;
        }
    }
    return false;
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### `add`

```java
/** Puts the element in. Average O(1), worst O(n). @return false when it was in already, and nothing changed */
public boolean add(T element) {
    if (contains(element)) {
        return false;
    }
    if (4 * (size + 1) > 3 * buckets.length) {
        grow();
    }
    int b = bucketOf(element);
    buckets[b] = new Node<>(element, buckets[b]);
    size++;
    return true;
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### `remove`

```java
/** Takes the element out. Average O(1), worst O(n). @return false when it was not in */
public boolean remove(T element) {
    int b = bucketOf(element);
    int before = size;
    Node<T> previous = null;
    for (Node<T> node = buckets[b]; node != null; node = node.next) {
        steps.compare();
        if (node.element.equals(element)) {
            if (previous == null) {
                buckets[b] = node.next;
            } else {
                previous.next = node.next;
            }
            size--;
            break;
        }
        previous = node;
    }
    return size < before;
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### `union`

```java
/** Union: everything that is in this set, the other, or both. O(n + m) on average. */
public GenericChainedHashSet<T> union(GenericChainedHashSet<T> other) {
    GenericChainedHashSet<T> both = new GenericChainedHashSet<>();
    for (int b = 0; b < buckets.length; b++) {
        both.addChain(buckets[b], null);
    }
    for (int b = 0; b < other.buckets.length; b++) {
        both.addChain(other.buckets[b], null);
    }
    return both;
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### `intersection`

```java
/** Intersection: only what is in both. O(n) on average: one look in the other set for each element here. */
public GenericChainedHashSet<T> intersection(GenericChainedHashSet<T> other) {
    GenericChainedHashSet<T> common = new GenericChainedHashSet<>();
    for (int b = 0; b < buckets.length; b++) {
        common.addChain(buckets[b], other);
    }
    return common;
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### `grow`

```java
/** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
private void grow() {
    Node<T>[] old = buckets;
    buckets = newBuckets(2 * old.length);
    for (int b = 0; b < old.length; b++) {
        Node<T> node = old[b];
        while (node != null) {
            Node<T> next = node.next;
            int to = bucketOf(node.element);
            node.next = buckets[to];
            buckets[to] = node;
            node = next;
        }
    }
}
```

From [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java).

### The functions they use

```java
/** Every element, bucket by bucket: a set has no order of its own. */
@Override
public String toString() {
    StringBuilder s = new StringBuilder("{");
    for (int b = 0; b < buckets.length; b++) {
        for (Node<T> node = buckets[b]; node != null; node = node.next) {
            s.append(s.length() > 1 ? ", " : "").append(node.element);
        }
    }
    return s.append('}').toString();
}
```

```java
/** Adds the elements of a chain, or only those that are also in {@code filter} when there is one. */
private void addChain(Node<T> node, GenericChainedHashSet<T> filter) {
    for (; node != null; node = node.next) {
        if (filter == null || filter.contains(node.element)) {
            add(node.element);
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/hashsetgeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericChainedHashSet.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSet.java) | A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average. |
| [GenericChainedHashSetDemo.java](src/main/java/com/jk/explore/hashsetgeneric/GenericChainedHashSetDemo.java) | Follows the guest list at a party door: in or not, no name twice, and two lists made into one. |
| [Guest.java](src/main/java/com/jk/explore/hashsetgeneric/Guest.java) | An invited guest: a type of our own. |
| [Lines.java](src/main/java/com/jk/explore/hashsetgeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Node.java](src/main/java/com/jk/explore/hashsetgeneric/Node.java) | One element, and the next element in the same bucket. |
| [StepCounter.java](src/main/java/com/jk/explore/hashsetgeneric/StepCounter.java) | Counts what a set operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/hashsetgeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericChainedHashSetTest.java](src/test/java/com/jk/explore/hashsetgeneric/GenericChainedHashSetTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-hash-set-v1](../04-hash-set-v1) | with loops, for one type of element |
| [04-hash-set-v2](../04-hash-set-v2) | recursively, for one type of element |
| **04-hash-set-v3** | with loops, for any type of element (this project) |
| [04-hash-set-v4](../04-hash-set-v4) | recursively, for any type of element |

---

Hashing. Before this: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · Next: [LRU Cache](../../hashing/05-lru-cache-v1) · [All projects](../../index.md)
