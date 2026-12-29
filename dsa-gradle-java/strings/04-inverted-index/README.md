# Inverted Index in Java

**For each word, the list of the pages it is on, like the index at the back of a book.**

![Inverted Index](docs/images/structure.svg)

An index as at the back of a book: for each word, the list of the pages it is on.

The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is sorted, and two lists can be walked side by side to find the pages with both words.

## The example

A book's index at the back, built by a program. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A cookbook without an index | page 1: Apple pie with cream |
| The index at the back | so go through the book once, and write down for each word on which pages it is |
| Looking up a word | apple is on the pages 1, 2, 5 |
| Two words at once | apples and cream: apple 1, 2, 5 and cream 1, 4, 5 |
| One more page | page 6 is about pear cake with cream, cream, and more cream |
| Good days and bad days | a book with 1,000 pages and 100,000 words, 1,000 of them different |

- **[The story, step by step](docs/inverted-index-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `addPage` | Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. |
| `find` | The entry of a word, or null when it is nowhere in the book. Average O(1). |
| `pagesWithBoth` | The pages that have both words. Always go on in the list whose page has the smaller number. O(a + b) for a and b pages. |
| `sorted` | All words in the order of the alphabet, as they are printed at the back of the book. O(w log w). |

The demo measures it, and prints:

```text
each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000
pages with two words: best 137, average 169.9, worst 179 steps
find: best and average O(1), worst O(w) for w words, when all are in the same bucket
pagesWithBoth: O(a + b), for words on a and on b pages; addPage: O(1) on average for each word
space: O(p), one number for each word on each page
```

## The operations in code

### `addPage`

```java
/** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. @return its number */
public int addPage(String text) {
    pages++;
    StringBuilder word = new StringBuilder();
    for (int i = 0; i <= text.length(); i++) {
        char letter = i < text.length() ? Character.toLowerCase(text.charAt(i)) : ' ';
        if (letter >= 'a' && letter <= 'z') {
            word.append(letter);
        } else if (word.length() > 0) {
            add(word.toString());
            word.setLength(0);
        }
    }
    return pages;
}
```

From [InvertedIndex.java](src/main/java/com/jk/explore/invertedindex/InvertedIndex.java).

### `find`

```java
/** The entry of a word, or null when it is nowhere in the book. Average O(1). */
public Entry find(String word) {
    for (Entry e = buckets[bucket(word)]; e != null; e = e.next) {
        steps.look();
        if (e.word.equals(word)) {
            return e;
        }
    }
    return null;
}
```

From [InvertedIndex.java](src/main/java/com/jk/explore/invertedindex/InvertedIndex.java).

### `pagesWithBoth`

```java
/**
 * The pages that have both words. Always go on in the list whose page has the smaller number.
 * O(a + b) for a and b pages.
 */
public int[] pagesWithBoth(String word, String other) {
    Entry a = find(word);
    Entry b = find(other);
    if (a == null || b == null) {
        return new int[0];
    }
    int[] both = new int[Math.min(a.count(), b.count())];
    int n = 0;
    int i = 0;
    int k = 0;
    while (i < a.count() && k < b.count()) {
        steps.step();
        int difference = a.page(i) - b.page(k);
        if (difference == 0) {
            both[n++] = a.page(i);
        }
        if (difference <= 0) {
            i++;
        }
        if (difference >= 0) {
            k++;
        }
    }
    int[] found = new int[n];
    for (int p = 0; p < n; p++) {
        found[p] = both[p];
    }
    return found;
}
```

From [InvertedIndex.java](src/main/java/com/jk/explore/invertedindex/InvertedIndex.java).

### `sorted`

```java
/** All words in the order of the alphabet, as they are printed at the back of the book. O(w log w). */
public Entry[] sorted() {
    Entry[] all = new Entry[words];
    int n = 0;
    for (Entry e : buckets) {
        for (; e != null; e = e.next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {              // a heap sort: the last word goes to the end
        Entry e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
    return all;
}
```

From [InvertedIndex.java](src/main/java/com/jk/explore/invertedindex/InvertedIndex.java).

### The functions they use

```java
/** Adds a page, unless it is there already. The pages come in order, so only the last one has to be checked. */
void add(int page) {
    if (count > 0 && pages[count - 1] == page) {
        return;
    }
    if (count == pages.length) {
        int[] more = new int[2 * count];
        for (int i = 0; i < count; i++) {
            more[i] = pages[i];
        }
        pages = more;
    }
    pages[count++] = page;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/invertedindex/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Entry.java](src/main/java/com/jk/explore/invertedindex/Entry.java) | A word of the index, and the numbers of all pages it is on. |
| [InvertedIndex.java](src/main/java/com/jk/explore/invertedindex/InvertedIndex.java) | An index as at the back of a book: for each word, the list of the pages it is on. |
| [InvertedIndexDemo.java](src/main/java/com/jk/explore/invertedindex/InvertedIndexDemo.java) | Follows a program that makes the index at the back of a small cookbook. |
| [Lines.java](src/main/java/com/jk/explore/invertedindex/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/invertedindex/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/invertedindex/StepCounter.java) | Counts what a question costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/invertedindex/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [InvertedIndexTest.java](src/test/java/com/jk/explore/invertedindex/InvertedIndexTest.java) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Suffix Array](../../strings/03-suffix-array) · Next: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · [All projects](../../index.md)
