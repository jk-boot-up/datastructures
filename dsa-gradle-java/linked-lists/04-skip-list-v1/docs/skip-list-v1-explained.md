# Skip List, Explained

## In one sentence

A skip list is a sorted linked list with extra express levels, chosen by coin tosses, so a search rides the highest level as far as it can, then drops down, taking about log2(n) steps on average.

## The picture

![level 1 calls at every station; each level above skips more of them](images/structure.png)

*level 1 calls at every station; each level above skips more of them*

## The everyday idea

Think of a railway line with two kinds of train. The stopping train calls at every station; the express calls only at a few big ones. To get to a small station near the end of the line, you ride the express as far as it goes without overshooting, then change to the stopping train for the last few stops. A skip list has several express services, each skipping more stations than the one below, and a search changes down, level by level, until it arrives.

## The story

### A train that stops everywhere

![Thirteen steps to Marden](images/story-1-1.png)

**Thirteen steps to Marden** Here is a railway line with sixteen stations, in the order of their kilometres. The picture shows only the first letter of each name, from A for Ashford to P for Pinner. They are kept in a sorted linked list. To find the station at kilometre fifty seven, the train starts at the beginning and stops everywhere. It takes thirteen steps to reach Marden. A sorted array could be searched by halves, but a list has no middle to jump to.

What the demo printed:

```
16 stations in order of kilometre, in one sorted linked list
find Marden, km 57: Marden after 13 steps, one station at a time
binary search cannot help: a linked list has no middle to jump to
```

### Express lines above it

![Each level skips about half of the one below](images/story-2-1.png)

**Each level skips about half of the one below** So we build express lines above it. The slow line, level one, stops everywhere. On level two, a train stops at about half of the stations. On level three at about a quarter, and on level four at even fewer. This is a skip list. Each station has one pointer for each level that it stands on.

What the demo printed:

```
level 4: Hailey Pinner
level 3: Denby Hailey Lydd Pinner
level 2: Bexley Denby Farley Hailey Jarrow Lydd Norley Pinner
```

### A coin decides

![About two pointers for each station](images/story-3-1.png)

**About two pointers for each station** Who decides which stations get an express? A coin. Each new station is on the lowest line. Then a coin is tossed: heads, and it is on the next line as well; tails, and it is not. No planning is needed. With many stations, chance makes each level about half as long as the one below. Sixteen stations need only thirty pointers.

What the demo printed:

```
30 forward pointers for 16 stations, instead of 16
```

### Ride the express, then change

![Hailey, Lydd, Marden: three steps](images/story-4-1.png)

**Hailey, Lydd, Marden: three steps** Now we look for kilometre fifty seven again. Take the top line, and ride as long as the next stop is not too far. Hailey is fine, but Pinner is past it. So change to the line below, and ride to Lydd. Go down again, and the next stop is Marden. Three steps instead of thirteen.

What the demo printed:

```
find km 57: Marden after 3 steps: Hailey, Lydd, Marden
```

### A station that is not there

![Norley is too far, so there is none](images/story-5-1.png)

**Norley is too far, so there is none** And kilometre sixty? The way is the same, and it goes on from Marden to the next stop. That is Norley, at kilometre sixty two, which is already too far. On the lowest line nothing lies in between, so there is no such station. Four steps are enough to be sure.

What the demo printed:

```
find km 60: no station after 4 steps, because Norley at km 62 is already too far
```

### A station opens

![Two pointers set, and nothing moves](images/story-6-1.png)

**Two pointers set, and nothing moves** A new station opens at kilometre fifty. On the way to its place, we remember where we changed lines. The coin puts Quarry on the lowest line only, so two pointers are set. No other station moves, and no other station changes its lines.

What the demo printed:

```
insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set
nothing is shifted, and no other station changes its levels
```

### A station closes

![One pointer on each of its four lines](images/story-7-1.png)

**One pointer on each of its four lines** Hailey is closed, although it stands on all four lines. On each line, the station before it now points past it. That is four pointers. A tree would have to be put back in balance now, but a skip list leaves everything to chance, and needs no repair.

What the demo printed:

```
remove Hailey, which was on 4 levels: 4 pointers changed, one on each
```

### An unlucky coin

![One line, and no express](images/story-8-1.png)

**One line, and no express** What if the coin always shows tails? Then there is only the slow line, and it takes thirteen steps to Marden again. This can happen, but with many stations it hardly ever does. And it depends only on the coin. No unlucky order of the stations can cause it.

What the demo printed:

```
every toss is tails, so there is 1 level and no express: 13 steps to Marden again
the shape depends on the coin and never on the order the stations are added
```

### What a search costs

![O(log n) on average](images/story-9-1.png)

**O(log n) on average** The demo looks for each of one thousand stations. It takes one step at best, about ten on average, and twenty four at worst. The plain list needs five hundred on average. So finding, adding and taking out are O of log n on average. The worst case is O of n, when the coin always shows tails.

What the demo printed:

```
find among 1,000: best 1, average 9.7, worst 24 steps, on 11 levels
one sorted linked list: best 1, average 500.5, worst 1,000 steps
find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
```

### The memory it needs

![About two pointers for each station](images/story-10-1.png)

**About two pointers for each station** And the memory? One thousand stations have about two thousand pointers, two for each: O of n. To sum up: a skip list is a sorted linked list with express lines, and a coin decides who gets one. It is as fast as a balanced tree, and much easier to write.

What the demo printed:

```
space: 2,031 forward pointers for 1,000 stations, about 2 each: O(n)
already in Java: java.util.concurrent.ConcurrentSkipListMap
```

## The operations, and what they cost

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Search | Ride each level as far as possible without passing, then drop a level | O(log n) expected | O(1) | 3 steps for Marden (13 on the stopping line); 9.7 on average at 1,000 stations |
| Insert | Search for the spot, toss coins for the height, link in on each level | O(log n) expected | O(1) | The search, plus 2 pointers per level |
| Remove | Search for it, then unlink it from every level it stands on | O(log n) expected | O(1) | The search, plus 1 pointer per level: 4 for Hailey |
| Walk in order | Follow the level 1 pointers from the head | O(n), linear | O(1) | One step per station |
| Worst case (unlucky coins) | Every station stays on level 1: a plain sorted list | O(n) | O(1) | 13 steps for Marden again |

## The verdict

Use a skip list when you need ordered data with fast search, insert and delete and would rather not write a balanced tree, or when many threads must change it at once, which is where the JDK uses it. When you need a guaranteed worst case, use a balanced tree; when the data never changes, a sorted array searched by halving is smaller and just as fast.

## How to recognise it in code you did not write

- A node with an array of next pointers, often `Node[] next` or `forward`.
- A `randomLevel()` method that loops while a random bit is set.
- A search loop over levels counting down, with an inner `while` riding each level.

## Where you have already met this

- Stopping and express trains; lifts that serve only some floors; skimming a book by chapter, then page, then line.
- `java.util.concurrent.ConcurrentSkipListMap` and `ConcurrentSkipListSet`.
- Redis sorted sets use a skip list inside.
