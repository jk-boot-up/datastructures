# Session Guide — Static Array

## By the end you can

- Explain why access by index is O(1), using base address + i x size.
- Implement insertion and deletion with shifts in the correct direction.
- Implement linear and binary search, and state their best, average and worst cases.
- Compare the static array with the dynamic array and the linked list.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | Seven separate variables | 4 min |
| 0:14 | One block of memory | 4 min |
| 0:18 | Straight to Thursday | 4 min |
| 0:22 | The hottest day | 4 min |
| 0:26 | One after another | 4 min |
| 0:30 | Half of it at a time | 4 min |
| 0:34 | Making room | 4 min |
| 0:38 | Closing a gap | 4 min |
| 0:42 | No room left | 4 min |
| 0:46 | Reading and searching | 4 min |
| 0:50 | Adding, taking out, and space | 4 min |
| 0:54 | Try it yourself | 10 min |

## Walkthrough

Start with the lockers analogy and draw ten boxes with indexes. Run the demo and compute the address of arr[3] on the board. Then trace linear search and then binary search on the sorted week, counting comparisons. After that, perform insert_at(2, 18) on paper, shifting from the end, and ask what goes wrong when shifting from the front. Finish with the complexity table and the comparison table, and point to the static-array-v2 project for the same operations written recursively.

## Exercises

See [exercises.md](exercises.md).
