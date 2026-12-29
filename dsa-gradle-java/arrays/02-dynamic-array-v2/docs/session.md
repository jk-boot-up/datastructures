# Session Guide — Dynamic Array (Recursive)

## By the end you can

- Turn each loop of a dynamic array into a recursion with a base case.
- Trace a recursive resize and draw its call stack.
- Explain why the time is unchanged but the extra space becomes O(n).
- Explain why an append can overflow the stack.

## Timetable

| Start | Topic | Time |
| --- | --- | --- |
| 0:00 | The everyday idea and the picture | 10 min |
| 0:10 | How long should it be? | 4 min |
| 0:14 | Size and capacity | 4 min |
| 0:18 | Twice the room | 4 min |
| 0:22 | Why twice as long? | 4 min |
| 0:26 | Moving a song to the front | 4 min |
| 0:30 | Giving room back | 4 min |
| 0:34 | One call for each song | 4 min |
| 0:38 | Adding a song | 4 min |
| 0:42 | Searching, and space | 4 min |
| 0:46 | Try it yourself | 14 min |

## Walkthrough

Start with the moving-helpers analogy. Put the loop `for (i = 0; i < size; i++) newArr[i] = arr[i];` beside `copy(i, newArr)` and match the parts. Run the demo and draw the stack of copy calls. Then point out that the counts equal the loop version's. After that, show the StackOverflowError and ask where the recursion was hidden.

## Exercises

See [exercises.md](exercises.md).
