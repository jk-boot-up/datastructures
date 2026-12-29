# Session Guide — Static Array (Recursive)

## By the end you can

- Identify the base case and the recursive case of a recursive method.
- Trace a recursion, and explain what the call stack holds at each moment.
- State the time and the extra (stack) space of each recursive operation.
- Decide when recursion is safe (logarithmic depth) and when a loop is better.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | A week in one array | 4 min |
| 0:14 | The total, one day at a time | 4 min |
| 0:18 | The hottest day | 4 min |
| 0:22 | One after another | 4 min |
| 0:26 | Half of it at a time | 4 min |
| 0:30 | Making room | 4 min |
| 0:34 | Closing a gap | 4 min |
| 0:38 | No room left | 4 min |
| 0:42 | A million readings | 4 min |
| 0:46 | Reading and searching | 4 min |
| 0:50 | Adding, taking out, and space | 4 min |
| 0:54 | Try it yourself | 10 min |

## Walkthrough

Start with the queue analogy. Trace sum(0) on the board, writing each call beneath the last, then return the values upwards. Run the demo and draw the call stack for traverse. Then trace recursive binary search and note that the depth equals the number of comparisons. After that, ask why shiftRight must start from the end. Next, show the StackOverflowError and compare it with the loop in the static-array-v1 project.

## Exercises

See [exercises.md](exercises.md).
