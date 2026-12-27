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
| 0:10 | A week in seven variables | 4 min |
| 0:14 | The same week in one array | 4 min |
| 0:18 | Which day was 24 degrees? | 4 min |
| 0:22 | Searching a sorted copy | 4 min |
| 0:26 | A reading that was left out | 4 min |
| 0:30 | A reading that was wrong | 4 min |
| 0:34 | No room left | 4 min |
| 0:38 | Moving to a bigger array | 4 min |
| 0:42 | Good days and bad days | 4 min |
| 0:46 | Try it yourself | 14 min |

## Walkthrough

Start with the lockers analogy and draw ten boxes with indexes. Then follow the station's story with the demo running. When it reads Thursday, compute the address of arr[3] on the board. When it looks for 24 degrees, trace linear search and then binary search on the sorted copy, counting comparisons. When the missing reading turns up, perform insertAt(2, 18) on paper, shifting from the end, and ask what goes wrong when shifting from the front. Before running the overflow, ask the learners to predict what happens to the reading of 30. Finish with the complexity table and the comparison table, and point to the static-array-v2 project for the same operations written recursively.

## Exercises

See [exercises.md](exercises.md).
