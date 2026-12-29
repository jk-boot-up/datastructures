# Session Guide — Dynamic Array

## By the end you can

- Explain the difference between size and capacity.
- Show why growing by one place costs about n squared over 2 copies and doubling about n.
- Count the shifts for an insertion or deletion in the middle.
- Say what amortised one step means, and when the rare slow append matters.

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
| 0:34 | Adding a song | 4 min |
| 0:38 | Searching, and space | 4 min |
| 0:42 | Try it yourself | 18 min |

## Walkthrough

Begin with the house-moving analogy. Run the demo and pause after its opening: ask the class to guess how many copies 1,000 songs cost when growing by one place, then reveal 499,494. Then add up 4 + 8 + 16 + ... + 512 on the board and compare with 1,020. After that, act out the insert with people standing in a row, everyone stepping right. Close with the memory trade-off, and compare Java's choice of 1.5.

## Exercises

See [exercises.md](exercises.md).
