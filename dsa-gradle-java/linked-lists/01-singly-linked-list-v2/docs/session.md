# Session Guide — Singly Linked List (Recursive)

## By the end you can

- State the recursive definition of a list, and use it to write count and display.
- Write changing operations that return the new first node.
- Explain how displayReverse and reverse use the way back up the recursion.
- State the time and stack space of each operation.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | A treasure hunt | 4 min |
| 0:14 | Each clue points at the next | 4 min |
| 0:18 | Walking along the list | 4 min |
| 0:22 | A new first clue | 4 min |
| 0:26 | A clue in between | 4 min |
| 0:30 | Where is the barn? | 4 min |
| 0:34 | A clue is taken away | 4 min |
| 0:38 | The hunt in reverse | 4 min |
| 0:42 | How deep the calls go | 4 min |
| 0:46 | Fast at the front | 4 min |
| 0:50 | Slow to search | 4 min |
| 0:54 | Try it yourself | 10 min |

## Walkthrough

Start with the team-of-finders analogy. Write count on the board from the definition. Run the demo and swap the two lines of display to get displayReverse. Then trace insertAtEnd and point out every `node.next =`. After that, trace reverse on three nodes with arrows. Next, show the StackOverflowError.

## Exercises

See [exercises.md](exercises.md).
