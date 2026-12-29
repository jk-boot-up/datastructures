# Session Guide — Circular Linked List

## By the end you can

- Draw a circular list with its single `last` pointer.
- Implement insertion at both ends in O(1), and explain why deletion at the end is O(n).
- Traverse with a do-while that stops back at the start.
- Simulate the counting-out game.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | After the last player | 4 min |
| 0:14 | Joining the two ends | 4 min |
| 0:18 | Taking turns | 4 min |
| 0:22 | Eve joins | 4 min |
| 0:26 | Fay joins, and Ann leaves | 4 min |
| 0:30 | Every third one is out | 4 min |
| 0:34 | What is quick | 4 min |
| 0:38 | What is slow | 4 min |
| 0:42 | Try it yourself | 18 min |

## Walkthrough

Start with the table analogy. Run the demo and show that last.next is the first node. Then perform insertAtEnd on the board as insert-at-beginning plus a move of last. After that, discuss why while (current != null) never stops. Play the counting-out game with the class.

## Exercises

See [exercises.md](exercises.md).
