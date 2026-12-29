# Deque, explained

**A doctor's waiting room where an urgent patient may join at the front: a line with two open ends.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Someone urgent arrives

![how can somebody join at the front?](images/someone-urgent-arrives.svg)

*how can somebody join at the front?*

Ann, Ben and Cara are waiting for the doctor. Then Dev arrives, and it is urgent. In a normal queue, people can only join at the end, so Dev would be seen last. And if they stand in a plain array, putting Dev in front means that everybody moves one place.

```text
waiting: Ann, Ben, Cara; then Dev arrives and cannot wait
a queue only lets people join at the rear: Dev would be seen last
in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000
```

## Round to the last place

![one write, and nobody moves](images/round-to-the-last-place.svg)

*one write, and nobody moves*

This is a deque, a queue with two ends. People can join and leave at both sides. It is an array that is used as a ring. The place before the first one is the last one. So Dev is simply written at the end of the array, and the front moves there. One write, and nobody moves. Read from the front, round the ring, the order is Dev, Ann, Ben, Cara.

```text
three join at the rear: | Ann (34) | Ben (61) | Cara (8) | - |, front at index 0
Dev joins at the front: | Ann (34) | Ben (61) | Cara (8) | Dev (70) |, front at index 3
1 write and no shifts: the place before index 0 is the last place
in order: [Dev (70), Ann (34), Ben (61), Cara (8)]
```

## The room is full

![four copied into an array twice as long](images/the-room-is-full.svg)

*four copied into an array twice as long*

Eve comes in, and all four places are taken. So the deque gets a new array, twice as long. The four are copied in their proper order, beginning at the front, and Eve is written behind them. This is slow, but because the room doubles each time, it happens only rarely.

```text
Eve needs a fifth place: 4 copies into an array of 8
| Dev (70) | Ann (34) | Ben (61) | Cara (8) | Eve (45) | - | - | - |
```

## Leaving at both ends

![one step at either end](images/leaving-at-both-ends.svg)

*one step at either end*

The doctor calls Dev, who leaves at the front. Eve was the last to arrive, does not want to wait, and goes home. Eve leaves at the rear. Both are one step. Only one of the two ends moves, and the others stay in their places.

```text
delete_front gives Dev (70): the doctor calls the next patient
delete_rear gives Eve (45): the last to arrive decides to go home
the front is Ann (34), the rear is Cara (8), 3 still waiting
delete_rear when nobody is left: underflow
```

## Two in one

![a stack or a queue, as you like](images/two-in-one.svg)

*a stack or a queue, as you like*

A deque can take the place of two other structures. Add and take at the same end, and it is a stack: last in, first out. Add at one end and take at the other, and it is a queue: first in, first out. Here it holds numbers instead of patients. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
insert_rear with delete_rear is a stack: 1, 2, 3 go in and 3 comes out
insert_rear with delete_front is a queue: now 1 comes out
that deque held addresses of ints and the room addresses of Patients: one type, void *, for both
```

## What it costs

![O(1), spread over many](images/what-it-costs.svg)

*O(1), spread over many*

What does it cost? Taking away is always one step. Adding is one step too, except when the array has to grow. The demo adds one thousand and twenty four, at both ends. The worst one takes five hundred and thirteen steps, but the average is only two. So adding is O of one, spread over many. The space is O of n, and while it grows, about half of the places can be empty. To sum up: a deque is quick at both ends.

```text
1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies
the worst one doubled the array; doubling is so rare that the average stays about 2
delete, front and rear: 1 step in the best, average and worst case
space: O(n), with at most about half of the places empty while it only grows
already in C: nothing; the standard library has no deque
```

## Everything the demo prints

```text
Someone urgent arrives
  waiting: Ann, Ben, Cara; then Dev arrives and cannot wait
  a queue only lets people join at the rear: Dev would be seen last
  in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000

A line with two open ends
  three join at the rear: | Ann (34) | Ben (61) | Cara (8) | - |, front at index 0
  Dev joins at the front: | Ann (34) | Ben (61) | Cara (8) | Dev (70) |, front at index 3
  1 write and no shifts: the place before index 0 is the last place
  in order: [Dev (70), Ann (34), Ben (61), Cara (8)]

The room is full
  Eve needs a fifth place: 4 copies into an array of 8
  | Dev (70) | Ann (34) | Ben (61) | Cara (8) | Eve (45) | - | - | - |

Seen, and gone home
  delete_front gives Dev (70): the doctor calls the next patient
  delete_rear gives Eve (45): the last to arrive decides to go home
  the front is Ann (34), the rear is Cara (8), 3 still waiting
  delete_rear when nobody is left: underflow

A stack and a queue in one
  insert_rear with delete_rear is a stack: 1, 2, 3 go in and 3 comes out
  insert_rear with delete_front is a queue: now 1 comes out
  that deque held addresses of ints and the room addresses of Patients: one type, void *, for both

Good days and bad days
  1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies
  the worst one doubled the array; doubling is so rare that the average stays about 2
  delete, front and rear: 1 step in the best, average and worst case
  space: O(n), with at most about half of the places empty while it only grows
  already in C: nothing; the standard library has no deque
```

[Back to the project](../README.md)
