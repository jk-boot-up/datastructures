# Session Guide — Dynamic Array (Generic)

## By the end you can

- Build a growable byte block with an element size.
- Explain why a resize copies bytes and invalidates pointers into the old block.
- Search with a comparison function.
- State that every cost equals the char * dynamic array's.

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

Start from the char * dynamic array and ask how to hold whole songs. Introduce elem_size and memcpy. Run the demo and compute 4 x 20 = 80 bytes. Then write compare_song together. Finish by rewriting resize with realloc (exercise three).

## Exercises

See [exercises.md](exercises.md).
