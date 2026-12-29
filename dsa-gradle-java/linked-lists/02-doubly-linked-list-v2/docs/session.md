# Session Guide — Doubly Linked List (Recursive)

## By the end you can

- Write one recursion that walks along next or along prev.
- Separate finding (recursive) from linking (O(1)).
- Reverse a doubly linked list recursively.
- State the time and stack space of each operation.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | Only forwards | 4 min |
| 0:14 | A pointer each way | 4 min |
| 0:18 | The bad photo goes | 4 min |
| 0:22 | Taking the last one | 4 min |
| 0:26 | Photos added anywhere | 4 min |
| 0:30 | Newest first | 4 min |
| 0:34 | The last photo | 4 min |
| 0:38 | How deep the calls go | 4 min |
| 0:42 | Fast at both ends | 4 min |
| 0:46 | Slow to search | 4 min |
| 0:50 | Try it yourself | 10 min |

## Walkthrough

Recall the doubly linked list. Trace displayBackward from the tail. Run the demo and ask why no recursion is needed at the ends. Then split each operation into its finding and its linking. After that, trace reverse on three nodes. Finish with the StackOverflowError.

## Exercises

See [exercises.md](exercises.md).
