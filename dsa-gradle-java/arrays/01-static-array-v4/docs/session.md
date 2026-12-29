# Session Guide — Static Array (Generic, Recursive)

## By the end you can

- Write a recursive method in a generic class, comparing elements with equals and compareTo.
- Identify the base cases of recursive linear search, binary search and findMax.
- State the time and stack space of each operation.
- Explain why generics change neither the time nor the depth.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | Two arrays that must agree | 4 min |
| 0:14 | One array of whole readings | 4 min |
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

Start with the queue analogy. Trace the recursive search for "Thu" on the board, one line per call. Run the demo and point out that the depth is 7 for every type. Then trace binary search on the sorted names. After that, show the StackOverflowError and compare with the loop in static-array-v3. Finish with the four-column comparison table.

## Exercises

See [exercises.md](exercises.md).
