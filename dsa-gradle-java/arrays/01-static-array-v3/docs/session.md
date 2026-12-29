# Session Guide — Static Array (Generic)

## By the end you can

- Write a class with a type parameter and use it with several element types.
- Explain why `new T[n]` is not allowed and how the array is created instead.
- Use `equals` for equality and `compareTo` for order, and say why `==` is wrong for objects.
- State that the costs of every operation are unchanged from the int version.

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
| 0:42 | Reading and searching | 4 min |
| 0:46 | Adding, taking out, and space | 4 min |
| 0:50 | Try it yourself | 10 min |

## Walkthrough

Start by showing the int static array and asking how to store day names: the answer "copy the class" leads to generics. Run the demo and draw references as arrows to objects. Then show `==` failing on `new String("Fri")`. After that, change `Reading.compareTo` to order by day and rerun findMax. Finish with the comparison table.

## Exercises

See [exercises.md](exercises.md).
