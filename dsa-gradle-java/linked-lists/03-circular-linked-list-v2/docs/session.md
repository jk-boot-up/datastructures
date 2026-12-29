# Session Guide — Circular Linked List (Recursive)

## By the end you can

- Choose the base case of a recursion on a circle: last, not null.
- Write recursive laps that find nodes, and O(1) linking.
- Derive and use the Josephus formula.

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
| 0:34 | Where does it stop? | 4 min |
| 0:38 | What is quick | 4 min |
| 0:42 | What is slow | 4 min |
| 0:46 | Try it yourself | 14 min |

## Walkthrough

Ask what the base case of count should be on a circle, and let the class discover that null never comes. Run the demo and trace count round the table. Then derive the Josephus formula from one round of the game. Finish with the StackOverflowError and the loop version of the formula.

## Exercises

See [exercises.md](exercises.md).
