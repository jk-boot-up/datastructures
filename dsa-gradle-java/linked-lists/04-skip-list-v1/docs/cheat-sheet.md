# Skip List — Cheat Sheet

**A skip list adds express levels on top of a sorted linked list, chosen by tossing coins, so a search rides the express as far as it can and then changes down: about log2(n) steps instead of n, on average.**

![level 1 calls at every station; each level above skips more of them](images/structure.png)

| | |
| --- | --- |
| **What it is** | A skip list is a sorted linked list with extra express levels, chosen by coin tosses, so a search rides the highest level as far as it can, then drops down, taking about log2(n) steps on average. |
| **Everyday picture** | A train line with stopping trains and express trains |
| **Use it when** | You need values kept in order, with fast search, insert and delete, and simple code; You want ordered data that many threads can change at once (the JDK's concurrent skip lists); You want the speed of a balanced tree without writing rotations |
| **Avoid it when** | You need a guaranteed worst case: a skip list is fast on average, and bad luck makes it slow; Memory is tight: the extra forward pointers cost about one extra pointer per value; The data never changes: a sorted array searched by halving is smaller and just as fast |
| **Already in Java** | `java.util.concurrent.ConcurrentSkipListMap` and `ConcurrentSkipListSet` |

## Costs

| Operation | What it does | Time: best / average / worst | Extra space | Steps, counted on the example |
| --- | --- | --- | --- | --- |
| Search | Ride each level as far as possible without passing, then drop a level | O(log n) expected | O(1) | 3 steps for Marden (13 on the stopping line); 9.7 on average at 1,000 stations |
| Insert | Search for the spot, toss coins for the height, link in on each level | O(log n) expected | O(1) | The search, plus 2 pointers per level |
| Remove | Search for it, then unlink it from every level it stands on | O(log n) expected | O(1) | The search, plus 1 pointer per level: 4 for Hailey |
| Walk in order | Follow the level 1 pointers from the head | O(n), linear | O(1) | One step per station |
| Worst case (unlucky coins) | Every station stays on level 1: a plain sorted list | O(n) | O(1) | 13 steps for Marden again |

## Watch out for

- **Forgetting to record the last station before the target on every level**: Keep a `before` array: while searching, store the last station visited on each level, then link in on each.
- **Linking the pointers in the wrong order**: On each level, first `box.next[l] = before[l].next[l]`, then `before[l].next[l] = box`.
- **Using the same random generator without a seed in tests**: Seed the coin in tests and demos, as `Coin.seeded(2026)` does.
- **Letting the height grow without limit**: Cap the height (`MAX_LEVEL`), about log2 of the largest size you expect.
