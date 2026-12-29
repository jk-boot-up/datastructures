# Suffix Array in Java

**Sort all endings of a text as in a dictionary, and any phrase is found by halves.**

![Suffix Array](docs/images/structure.svg)

All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly.

An ending begins at one place and goes on to the end of the text. Only the places are stored. A phrase can begin anywhere, and then it is the beginning of an ending. All endings that begin with it stand next to each other.

## The example

Finding a phrase anywhere in a book. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A phrase can begin anywhere | a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word |
| All endings of a text | take the text banana; it has 6 endings, one from each letter on: |
| Sorted as in a dictionary | 5 a |
| Finding a phrase | where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary |
| What is there twice | endings that begin alike are neighbours, so compare each one with the next |
| Good days and bad days | a book with 5,130 letters: treasure is at 3,994, after 24 looks, and reading up to it takes 3,994 |

- **[The story, step by step](docs/suffix-array-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `SuffixArray` | Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. |
| `count` | How often a phrase is in the text. O(m log n) for a phrase of m letters. |
| `find` | All places where a phrase begins, in the order of the endings. O(m log n + k) for k places. |

The demo measures it, and prints:

```text
1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks
count and find: O(m log n), for a phrase of m letters in a text of n, at best and at worst
to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike
space: O(n), one number for each letter of the text
```

## The operations in code

### `SuffixArray`

```java
/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
public SuffixArray(String text) {
    this.text = text;
    int n = text.length();
    int[] from = new int[n];
    int[] to = new int[n];
    for (int i = 0; i < n; i++) {
        from[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {            // sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ...
        for (int left = 0; left < n; left += 2 * width) {
            int middle = Math.min(left + width, n);
            int right = Math.min(left + 2 * width, n);
            int a = left;
            int b = middle;
            for (int i = left; i < right; i++) {
                boolean takeLeft = b == right || a < middle && endsBefore(from[a], from[b]);
                to[i] = takeLeft ? from[a++] : from[b++];
            }
        }
        int[] other = from;
        from = to;
        to = other;
    }
    starts = from;
}
```

From [SuffixArray.java](src/main/java/com/jk/explore/suffixarray/SuffixArray.java).

### `count`

```java
/** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
public int count(String phrase) {
    return firstFrom(phrase, true) - firstFrom(phrase, false);
}
```

From [SuffixArray.java](src/main/java/com/jk/explore/suffixarray/SuffixArray.java).

### `find`

```java
/** All places where a phrase begins, in the order of the endings. O(m log n + k) for k places. */
public int[] find(String phrase) {
    int first = firstFrom(phrase, false);
    int[] places = new int[firstFrom(phrase, true) - first];
    for (int i = 0; i < places.length; i++) {
        places[i] = starts[first + i];
    }
    return places;
}
```

From [SuffixArray.java](src/main/java/com/jk/explore/suffixarray/SuffixArray.java).

### The functions they use

```java
/**
 * The longest phrase that is there at least twice. Two endings that share it are neighbours, so it is enough to
 * compare each ending with the next one.
 */
public String longestRepeated() {
    int place = 0;
    int longest = 0;
    for (int rank = 1; rank < starts.length; rank++) {
        int same = sharedLetters(starts[rank - 1], starts[rank]);
        if (same > longest) {
            longest = same;
            place = starts[rank];
        }
    }
    return text.substring(place, place + longest);
}
```

```java
/** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
private int firstFrom(String phrase, boolean after) {
    int low = 0;
    int high = starts.length;
    while (low < high) {
        int middle = (low + high) / 2;
        steps.look();
        int order = compare(starts[middle], phrase);
        if (order < 0 || after && order == 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}
```

```java
/** Below 0, 0 or above 0 when the ending comes before the phrase, begins with it, or comes after it. */
private int compare(int start, String phrase) {
    for (int i = 0; i < phrase.length(); i++) {
        if (start + i == text.length()) {
            return -1;                      // the ending is over, and shorter words come first
        }
        int difference = text.charAt(start + i) - phrase.charAt(i);
        if (difference != 0) {
            return difference;
        }
    }
    return 0;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/suffixarray/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/suffixarray/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/suffixarray/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [StepCounter.java](src/main/java/com/jk/explore/suffixarray/StepCounter.java) | Counts what a search costs, so the demo prints real numbers instead of claims. |
| [SuffixArray.java](src/main/java/com/jk/explore/suffixarray/SuffixArray.java) | All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly. |
| [SuffixArrayDemo.java](src/main/java/com/jk/explore/suffixarray/SuffixArrayDemo.java) | Follows a reader who looks for phrases in a book, wherever they begin. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/suffixarray/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [SuffixArrayTest.java](src/test/java/com/jk/explore/suffixarray/SuffixArrayTest.java) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Rope](../../strings/02-rope-v1) · Next: [Inverted Index](../../strings/04-inverted-index) · [All projects](../../index.md)
