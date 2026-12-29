# Session Guide — Dynamic Array (Generic)

## By the end you can

- Write a generic class on an `Object[]` cast to `T[]`.
- Explain that a resize copies references, not objects.
- Explain why freed places must be set to null.
- State that every cost is unchanged from the String-only dynamic array.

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
| 0:34 | Songs, numbers, anything | 4 min |
| 0:38 | Adding a song | 4 min |
| 0:42 | Searching, and space | 4 min |
| 0:46 | Try it yourself | 14 min |

## Walkthrough

Show the String-only DynamicArray and ask how to store songs. Replace String with T and hit `new T[n]`; introduce the Object[] cast. Run the demo and draw references as arrows and show they are copied. Then show equals finding a separately made Song. After that, discuss the memory leak a leftover reference causes. Finish by opening the source of java.util.ArrayList and finding elementData.

## Exercises

See [exercises.md](exercises.md).
