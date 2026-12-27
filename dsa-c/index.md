# Data Structures in C — Course Index

Every classic data structure as its own C17 project with a Makefile, built from scratch and explained for complete beginners, each with a narrated video and an interactive animation. Most structures also have a generic version, written with `void *` elements so it holds any type. The plan is in [PLAN.md](PLAN.md); new to the subject? Begin with [Start here](START-HERE.md).

## Progress

**7 of 156 done**, 21 with code ready and no video yet, 128 planned.

| Category | Done | Code ready | Planned | Total |
| --- | ---: | ---: | ---: | ---: |
| [Arrays](#arrays) | 7 | 1 | 0 | 8 |
| [Linked lists](#linked-lists) | 0 | 12 | 4 | 16 |
| [Stacks and queues](#stacks-and-queues) | 0 | 8 | 0 | 8 |
| [Hashing](#hashing) | 0 | 0 | 18 | 18 |
| [Trees](#trees) | 0 | 0 | 49 | 49 |
| [Heaps and priority queues](#heaps-and-priority-queues) | 0 | 0 | 24 | 24 |
| [Graphs](#graphs) | 0 | 0 | 14 | 14 |
| [Strings and text](#strings-and-text) | 0 | 0 | 5 | 5 |
| [Probabilistic](#probabilistic) | 0 | 0 | 6 | 6 |
| [Specialised](#specialised) | 0 | 0 | 8 | 8 |
| **All** | **7** | **21** | **128** | **156** |

## Arrays

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 1 | [Static Array v1 (Loops)](arrays/01-static-array-v1/README.md) | A week of daily temperatures, one numbered slot per day | ✅ done | [README](arrays/01-static-array-v1/README.md) · [explained](arrays/01-static-array-v1/docs/static-array-v1-explained.md) · [animation](arrays/01-static-array-v1/docs/animation.html) · [cheat sheet](arrays/01-static-array-v1/docs/cheat-sheet.md) · [YouTube](arrays/01-static-array-v1/docs/youtube.md) |
| 2 | [Static Array v2 (Recursive)](arrays/01-static-array-v2/README.md) | The same operations, written recursively | ✅ done | [README](arrays/01-static-array-v2/README.md) · [explained](arrays/01-static-array-v2/docs/static-array-v2-explained.md) · [animation](arrays/01-static-array-v2/docs/animation.html) · [cheat sheet](arrays/01-static-array-v2/docs/cheat-sheet.md) · [YouTube](arrays/01-static-array-v2/docs/youtube.md) |
| 3 | [Static Array v3 (Generic)](arrays/01-static-array-v3/README.md) | The same structure for any type, through void * | ✅ done | [README](arrays/01-static-array-v3/README.md) · [explained](arrays/01-static-array-v3/docs/static-array-v3-explained.md) · [animation](arrays/01-static-array-v3/docs/animation.html) · [cheat sheet](arrays/01-static-array-v3/docs/cheat-sheet.md) · [YouTube](arrays/01-static-array-v3/docs/youtube.md) |
| 4 | [Static Array v4 (Generic, Recursive)](arrays/01-static-array-v4/README.md) | Generic and recursive: void * elements, operations written recursively | ✅ done | [README](arrays/01-static-array-v4/README.md) · [explained](arrays/01-static-array-v4/docs/static-array-v4-explained.md) · [animation](arrays/01-static-array-v4/docs/animation.html) · [cheat sheet](arrays/01-static-array-v4/docs/cheat-sheet.md) · [YouTube](arrays/01-static-array-v4/docs/youtube.md) |
| 5 | [Dynamic Array v1 (Loops)](arrays/02-dynamic-array-v1/README.md) | A music playlist that grows as songs are added | ✅ done | [README](arrays/02-dynamic-array-v1/README.md) · [explained](arrays/02-dynamic-array-v1/docs/dynamic-array-v1-explained.md) · [animation](arrays/02-dynamic-array-v1/docs/animation.html) · [cheat sheet](arrays/02-dynamic-array-v1/docs/cheat-sheet.md) · [YouTube](arrays/02-dynamic-array-v1/docs/youtube.md) |
| 6 | [Dynamic Array v2 (Recursive)](arrays/02-dynamic-array-v2/README.md) | The same operations, written recursively | ✅ done | [README](arrays/02-dynamic-array-v2/README.md) · [explained](arrays/02-dynamic-array-v2/docs/dynamic-array-v2-explained.md) · [animation](arrays/02-dynamic-array-v2/docs/animation.html) · [cheat sheet](arrays/02-dynamic-array-v2/docs/cheat-sheet.md) · [YouTube](arrays/02-dynamic-array-v2/docs/youtube.md) |
| 7 | [Dynamic Array v3 (Generic)](arrays/02-dynamic-array-v3/README.md) | The same structure for any type, through void * | ✅ done | [README](arrays/02-dynamic-array-v3/README.md) · [explained](arrays/02-dynamic-array-v3/docs/dynamic-array-v3-explained.md) · [animation](arrays/02-dynamic-array-v3/docs/animation.html) · [cheat sheet](arrays/02-dynamic-array-v3/docs/cheat-sheet.md) · [YouTube](arrays/02-dynamic-array-v3/docs/youtube.md) |
| 8 | [Dynamic Array v4 (Generic, Recursive)](arrays/02-dynamic-array-v4/src) | Generic and recursive: void * elements, operations written recursively | 🛠 code ready | [code](arrays/02-dynamic-array-v4/src) |

## Linked lists

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 9 | [Singly Linked List v1 (Loops)](linked-lists/01-singly-linked-list-v1/src) | A treasure hunt: each clue says where the next one is | 🛠 code ready | [code](linked-lists/01-singly-linked-list-v1/src) |
| 10 | [Singly Linked List v2 (Recursive)](linked-lists/01-singly-linked-list-v2/src) | The same operations, written recursively | 🛠 code ready | [code](linked-lists/01-singly-linked-list-v2/src) |
| 11 | [Singly Linked List v3 (Generic)](linked-lists/01-singly-linked-list-v3/src) | The same structure for any type, through void * | 🛠 code ready | [code](linked-lists/01-singly-linked-list-v3/src) |
| 12 | [Singly Linked List v4 (Generic, Recursive)](linked-lists/01-singly-linked-list-v4/src) | Generic and recursive: void * elements, operations written recursively | 🛠 code ready | [code](linked-lists/01-singly-linked-list-v4/src) |
| 13 | [Doubly Linked List v1 (Loops)](linked-lists/02-doubly-linked-list-v1/src) | A photo viewer with Previous and Next | 🛠 code ready | [code](linked-lists/02-doubly-linked-list-v1/src) |
| 14 | [Doubly Linked List v2 (Recursive)](linked-lists/02-doubly-linked-list-v2/src) | The same operations, written recursively | 🛠 code ready | [code](linked-lists/02-doubly-linked-list-v2/src) |
| 15 | [Doubly Linked List v3 (Generic)](linked-lists/02-doubly-linked-list-v3/src) | The same structure for any type, through void * | 🛠 code ready | [code](linked-lists/02-doubly-linked-list-v3/src) |
| 16 | [Doubly Linked List v4 (Generic, Recursive)](linked-lists/02-doubly-linked-list-v4/src) | Generic and recursive: void * elements, operations written recursively | 🛠 code ready | [code](linked-lists/02-doubly-linked-list-v4/src) |
| 17 | [Circular Linked List v1 (Loops)](linked-lists/03-circular-linked-list-v1/src) | Taking turns in a board game, round and round | 🛠 code ready | [code](linked-lists/03-circular-linked-list-v1/src) |
| 18 | [Circular Linked List v2 (Recursive)](linked-lists/03-circular-linked-list-v2/src) | The same operations, written recursively | 🛠 code ready | [code](linked-lists/03-circular-linked-list-v2/src) |
| 19 | [Circular Linked List v3 (Generic)](linked-lists/03-circular-linked-list-v3/src) | The same structure for any type, through void * | 🛠 code ready | [code](linked-lists/03-circular-linked-list-v3/src) |
| 20 | [Circular Linked List v4 (Generic, Recursive)](linked-lists/03-circular-linked-list-v4/src) | Generic and recursive: void * elements, operations written recursively | 🛠 code ready | [code](linked-lists/03-circular-linked-list-v4/src) |
| 21 | Skip List v1 (Loops) | A train line with stopping and express services | planned |  |
| 22 | Skip List v2 (Recursive) | The same operations, written recursively | planned |  |
| 23 | Skip List v3 (Generic) | The same structure for any type, through void * | planned |  |
| 24 | Skip List v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |

## Stacks and queues

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 25 | [Stack v1 (Loops)](stacks-and-queues/01-stack-v1/src) | A text editor's undo, and a browser's back button | 🛠 code ready | [code](stacks-and-queues/01-stack-v1/src) |
| 26 | [Stack v2 (Generic)](stacks-and-queues/01-stack-v2/src) | The same structure for any type, through void * | 🛠 code ready | [code](stacks-and-queues/01-stack-v2/src) |
| 27 | [Queue v1 (Loops)](stacks-and-queues/02-queue-v1/src) | Documents waiting at an office printer | 🛠 code ready | [code](stacks-and-queues/02-queue-v1/src) |
| 28 | [Queue v2 (Generic)](stacks-and-queues/02-queue-v2/src) | The same structure for any type, through void * | 🛠 code ready | [code](stacks-and-queues/02-queue-v2/src) |
| 29 | [Circular Buffer v1 (Loops)](stacks-and-queues/03-circular-buffer-v1/src) | A dashcam that keeps only the last minute of footage | 🛠 code ready | [code](stacks-and-queues/03-circular-buffer-v1/src) |
| 30 | [Circular Buffer v2 (Generic)](stacks-and-queues/03-circular-buffer-v2/src) | The same structure for any type, through void * | 🛠 code ready | [code](stacks-and-queues/03-circular-buffer-v2/src) |
| 31 | [Deque v1 (Loops)](stacks-and-queues/04-deque-v1/src) | A hospital waiting room where urgent cases join at the front | 🛠 code ready | [code](stacks-and-queues/04-deque-v1/src) |
| 32 | [Deque v2 (Generic)](stacks-and-queues/04-deque-v2/src) | The same structure for any type, through void * | 🛠 code ready | [code](stacks-and-queues/04-deque-v2/src) |

## Hashing

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 33 | Hash Table with Separate Chaining v1 (Loops) | A library's shelves, one shelf per first letter | planned |  |
| 34 | Hash Table with Separate Chaining v2 (Recursive) | The same operations, written recursively | planned |  |
| 35 | Hash Table with Separate Chaining v3 (Generic) | The same structure for any type, through void * | planned |  |
| 36 | Hash Table with Separate Chaining v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 37 | Hash Table with Open Addressing v1 (Loops) | A car park: if your bay is taken, try the next one | planned |  |
| 38 | Hash Table with Open Addressing v2 (Generic) | The same structure for any type, through void * | planned |  |
| 39 | Cuckoo Hash Table v1 (Loops) | Two possible lockers per coat; a newcomer can move one along | planned |  |
| 40 | Cuckoo Hash Table v2 (Generic) | The same structure for any type, through void * | planned |  |
| 41 | Hash Set v1 (Loops) | The guest list at a party door: in or not | planned |  |
| 42 | Hash Set v2 (Recursive) | The same operations, written recursively | planned |  |
| 43 | Hash Set v3 (Generic) | The same structure for any type, through void * | planned |  |
| 44 | Hash Set v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 45 | LRU Cache v1 (Loops) | A small desk that keeps only the books you used most recently | planned |  |
| 46 | LRU Cache v2 (Generic) | The same structure for any type, through void * | planned |  |
| 47 | Consistent Hash Ring v1 (Loops) | Sharing out the library's books when a new branch opens | planned |  |
| 48 | Consistent Hash Ring v2 (Recursive) | The same operations, written recursively | planned |  |
| 49 | Consistent Hash Ring v3 (Generic) | The same structure for any type, through void * | planned |  |
| 50 | Consistent Hash Ring v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |

## Trees

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 51 | Binary Tree v1 (Loops) | A family tree, and the ways to walk it | planned |  |
| 52 | Binary Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 53 | Binary Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 54 | Binary Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 55 | Binary Search Tree v1 (Loops) | A guessing game: higher or lower? | planned |  |
| 56 | Binary Search Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 57 | Binary Search Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 58 | Binary Search Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 59 | AVL Tree v1 (Loops) | The same guessing game, kept fair as names are added | planned |  |
| 60 | AVL Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 61 | AVL Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 62 | AVL Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 63 | Red-Black Tree v1 (Loops) | A dictionary that must stay fast whatever order words arrive in | planned |  |
| 64 | Red-Black Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 65 | Red-Black Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 66 | Red-Black Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 67 | Splay Tree v1 (Loops) | A phone that brings your most-called contacts to the top | planned |  |
| 68 | Splay Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 69 | Splay Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 70 | Splay Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 71 | Treap v1 (Loops) | A queue of tickets where a coin toss keeps the line balanced | planned |  |
| 72 | Treap v2 (Recursive) | The same operations, written recursively | planned |  |
| 73 | Treap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 74 | Treap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 75 | B-Tree v1 (Loops) | A library catalogue stored in drawers, many cards per drawer | planned |  |
| 76 | B-Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 77 | B-Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 78 | B-Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 79 | B+ Tree v1 (Loops) | Bank transactions between two dates, read in order | planned |  |
| 80 | B+ Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 81 | B+ Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 82 | B+ Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 83 | Trie v1 (Loops) | A phone keyboard suggesting the rest of a word | planned |  |
| 84 | Trie v2 (Recursive) | The same operations, written recursively | planned |  |
| 85 | Radix Tree v1 (Loops) | The same suggestions, with shared beginnings stored once | planned |  |
| 86 | Radix Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 87 | Ternary Search Tree v1 (Loops) | A spell-checker's word list, using less memory | planned |  |
| 88 | Ternary Search Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 89 | Segment Tree v1 (Loops) | Rainfall between any two days of the year, with corrections | planned |  |
| 90 | Segment Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 91 | Fenwick Tree | A running total of steps walked, updated every day | planned |  |
| 92 | Interval Tree v1 (Loops) | Which meetings clash with this one? | planned |  |
| 93 | Interval Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 94 | Interval Tree v3 (Generic) | The same structure for any type, through void * | planned |  |
| 95 | Interval Tree v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 96 | k-d Tree v1 (Loops) | The nearest bus stop to where you are standing | planned |  |
| 97 | k-d Tree v2 (Recursive) | The same operations, written recursively | planned |  |
| 98 | Quadtree v1 (Loops) | Finding every tree in a park on a map, zooming in | planned |  |
| 99 | Quadtree v2 (Recursive) | The same operations, written recursively | planned |  |

## Heaps and priority queues

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 100 | Binary Heap v1 (Loops) | A hospital emergency department: the most urgent first | planned |  |
| 101 | Binary Heap v2 (Recursive) | The same operations, written recursively | planned |  |
| 102 | Binary Heap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 103 | Binary Heap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 104 | d-ary Heap v1 (Loops) | The same triage, with fewer levels to climb | planned |  |
| 105 | d-ary Heap v2 (Recursive) | The same operations, written recursively | planned |  |
| 106 | d-ary Heap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 107 | d-ary Heap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 108 | Indexed Priority Queue v1 (Loops) | An airport board where a flight's delay changes its place | planned |  |
| 109 | Indexed Priority Queue v2 (Generic) | The same structure for any type, through void * | planned |  |
| 110 | Leftist Heap v1 (Loops) | Merging two hospitals' waiting lists | planned |  |
| 111 | Leftist Heap v2 (Recursive) | The same operations, written recursively | planned |  |
| 112 | Leftist Heap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 113 | Leftist Heap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 114 | Pairing Heap v1 (Loops) | A fast, simple mergeable waiting list | planned |  |
| 115 | Pairing Heap v2 (Recursive) | The same operations, written recursively | planned |  |
| 116 | Pairing Heap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 117 | Pairing Heap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 118 | Binomial Heap v1 (Loops) | Merging tournaments of players in logarithmic time | planned |  |
| 119 | Binomial Heap v2 (Recursive) | The same operations, written recursively | planned |  |
| 120 | Binomial Heap v3 (Generic) | The same structure for any type, through void * | planned |  |
| 121 | Binomial Heap v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 122 | Fibonacci Heap v1 (Loops) | A sat-nav improving its best-known times as roads are checked | planned |  |
| 123 | Fibonacci Heap v2 (Generic) | The same structure for any type, through void * | planned |  |

## Graphs

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 124 | Adjacency Matrix v1 (Loops) | Which of five friends know each other | planned |  |
| 125 | Adjacency Matrix v2 (Recursive) | The same operations, written recursively | planned |  |
| 126 | Adjacency Matrix v3 (Generic) | The same structure for any type, through void * | planned |  |
| 127 | Adjacency Matrix v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 128 | Adjacency List v1 (Loops) | A city's one-way streets | planned |  |
| 129 | Adjacency List v2 (Recursive) | The same operations, written recursively | planned |  |
| 130 | Adjacency List v3 (Generic) | The same structure for any type, through void * | planned |  |
| 131 | Adjacency List v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
| 132 | Edge List v1 (Loops) | Every road with its length, sorted for planning cables | planned |  |
| 133 | Edge List v2 (Generic) | The same structure for any type, through void * | planned |  |
| 134 | Disjoint Set (Union-Find) v1 (Loops) | Islands joined by bridges: are these two towns connected? | planned |  |
| 135 | Disjoint Set (Union-Find) v2 (Recursive) | The same operations, written recursively | planned |  |
| 136 | Disjoint Set (Union-Find) v3 (Generic) | The same structure for any type, through void * | planned |  |
| 137 | Disjoint Set (Union-Find) v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |

## Strings and text

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 138 | Gap Buffer | Typing in a text editor | planned |  |
| 139 | Rope v1 (Loops) | Editing a whole novel without copying it each time | planned |  |
| 140 | Rope v2 (Recursive) | The same operations, written recursively | planned |  |
| 141 | Suffix Array | Finding a phrase anywhere in a book | planned |  |
| 142 | Inverted Index | A book's index at the back, built by a program | planned |  |

## Probabilistic

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 143 | Bloom Filter v1 (Loops) | Has this web address already been visited by the crawler? | planned |  |
| 144 | Bloom Filter v2 (Generic) | The same structure for any type, through void * | planned |  |
| 145 | Count-Min Sketch v1 (Loops) | Which hashtags are trending right now? | planned |  |
| 146 | Count-Min Sketch v2 (Generic) | The same structure for any type, through void * | planned |  |
| 147 | HyperLogLog v1 (Loops) | How many different people visited a website today? | planned |  |
| 148 | HyperLogLog v2 (Generic) | The same structure for any type, through void * | planned |  |

## Specialised

| # | Data structure | Worked example | Status | Material |
| ---: | --- | --- | --- | --- |
| 149 | Bit Set | Which seats in a cinema row are booked | planned |  |
| 150 | Sparse Matrix | Who follows whom among a million users, mostly nobody | planned |  |
| 151 | Sparse Table v1 (Loops) | The coldest day in any range of a year's temperatures | planned |  |
| 152 | Sparse Table v2 (Recursive) | The same operations, written recursively | planned |  |
| 153 | Persistent List v1 (Loops) | Every earlier version of a document, kept for free | planned |  |
| 154 | Persistent List v2 (Recursive) | The same operations, written recursively | planned |  |
| 155 | Persistent List v3 (Generic) | The same structure for any type, through void * | planned |  |
| 156 | Persistent List v4 (Generic, Recursive) | Generic and recursive: void * elements, operations written recursively | planned |  |
