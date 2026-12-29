# Session Guide — Static Array (Generic, Recursive)

## By the end you can

- Write recursive functions over a generic byte-block array, driven by comparison functions.
- Identify the base cases of recursive linear search, binary search and find_max.
- State the time and stack space of each operation.
- Explain why neither void * nor recursion changes the time.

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

Start with the queue-of-helpers analogy. Trace the recursive search for "Thu" on the board. Run the demo and point out that the depth is 7 for every type. Then pass the two comparison functions to find_max. After that, show the child process stopped by SIGSEGV. Finish with the four-column table.

## Exercises

See [exercises.md](exercises.md).
