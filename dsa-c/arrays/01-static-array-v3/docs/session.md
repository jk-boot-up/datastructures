# Session Guide — Static Array (Generic)

## By the end you can

- Store any element type in a byte block with an element size.
- Compute an element's address as data + i x elem_size.
- Write comparison functions, including one for an array of pointers.
- Explain what is lost: type checking.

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

Start from the int static array and ask how to store day names without copying the code. Introduce `void *`, `sizeof` and `memcpy`. Run the demo and compute data + 36 on the board. Then write compare_name together and show `==` failing. Finish by calling qsort and bsearch on the same block.

## Exercises

See [exercises.md](exercises.md).
