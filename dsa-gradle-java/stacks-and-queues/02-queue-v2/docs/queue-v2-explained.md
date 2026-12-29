# Queue, explained

**Documents wait for a printer: the first one in is the first one out, and nobody else has to move.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Everybody moves up

![in an array, everyone moves up](images/everybody-moves-up.svg)

*in an array, everyone moves up*

Documents wait for a printer. The one that came first is printed first. If they stand in an array, then after each printed document, all the others move up one place. With one thousand documents, nine hundred and ninety nine move for the first one alone, and nearly half a million for all of them.

```text
1,000 documents in an array, and the first one prints: 999 shifts
by the time all have printed: 499,500 shifts
```

## Joining at the rear

![enqueue: join at the rear](images/joining-at-the-rear.svg)

*enqueue: join at the rear*

A queue does it better. Here each document only points at the one behind it. The queue remembers two places: the front, where documents leave, and the rear, where they join. A new one is linked behind the rear. This is called enqueue, and it is one step.

```text
enqueue, three times: 3 steps
front -> report (12p) -> poster (1p) -> invoice (2p) <- rear
front() = report (12p), rear() = invoice (2p)
```

## Leaving at the front

![dequeue: the front moves on](images/leaving-at-the-front.svg)

*dequeue: the front moves on*

The printer takes the report from the front. This is called dequeue. The front moves on to the poster, and nobody else moves. Meanwhile a ticket arrives, and joins at the rear. First in, first out: that is fair, and it is the whole idea of a queue.

```text
dequeue() = report (12p): 1 step, and nobody shifts
a ticket arrives and waits its turn: front -> poster (1p) -> invoice (2p) -> ticket (1p) <- rear
```

## How long until mine?

![two documents are ahead](images/how-long-until-mine.svg)

*two documents are ahead*

Somebody asks how long it will take until the ticket is printed. The queue has to be walked from the front, document by document. There are two ahead of it. This is slower, but a queue does not have to do it often.

```text
search(ticket): 2 ahead of it, 3 nodes visited
```

## The last one

![both ends must be emptied](images/the-last-one.svg)

*both ends must be emptied*

The poster, the invoice and the ticket are printed. When the last one leaves, there is one thing to remember. Not only the front is empty now, but the rear too. If the rear still pointed at the old ticket, the next document would be lost. From an empty queue, nothing can be taken, and the queue says so.

```text
dequeue() = poster (1p)
dequeue() = invoice (2p)
dequeue() = ticket (1p)
front and rear: empty, and both pointers are null
dequeue() again: underflow: the queue is empty
```

## The ticket machine

![the same queue, now with numbers](images/the-ticket-machine.svg)

*the same queue, now with numbers*

The same office has a ticket machine, where the numbers of the visitors wait in line. It is the same queue, but with numbers instead of documents. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

```text
GenericQueue<Integer> for the ticket machine: front -> 41 -> 42 -> 43 <- rear
the same enqueue and dequeue; only the type written in the angle brackets changes
a PrintJob put on the ticket queue does not compile
```

## What it costs

![O(1) at both ends](images/what-it-costs.svg)

*O(1) at both ends*

What does it cost? Enqueue and dequeue take one step each, in the best, the average and the worst case: O of one. Searching is O of n. The space is one node for each document that waits, and nothing is kept in reserve. To sum up: first in, first out. Queues are found wherever work arrives faster than it can be done, in printers, in web servers, and at every counter.

```text
enqueue: best 1, average 1.0, worst 1 step
search: best 1, average 500.5, worst 1,000 steps
space: one node for each document waiting, O(n), and nothing kept in reserve
already in Java: the java.util.Queue interface; ArrayDeque is the usual class behind it
```

## Everything the demo prints

```text
A line where everyone keeps moving up
  1,000 documents in an array, and the first one prints: 999 shifts
  by the time all have printed: 499,500 shifts

Documents joining at the rear
  enqueue, three times: 3 steps
  front -> report (12p) -> poster (1p) -> invoice (2p) <- rear
  front() = report (12p), rear() = invoice (2p)

Printing from the front
  dequeue() = report (12p): 1 step, and nobody shifts
  a ticket arrives and waits its turn: front -> poster (1p) -> invoice (2p) -> ticket (1p) <- rear

How long until mine?
  search(ticket): 2 ahead of it, 3 nodes visited

The last document prints
  dequeue() = poster (1p)
  dequeue() = invoice (2p)
  dequeue() = ticket (1p)
  front and rear: empty, and both pointers are null
  dequeue() again: underflow: the queue is empty

One queue, any type
  GenericQueue<Integer> for the ticket machine: front -> 41 -> 42 -> 43 <- rear
  the same enqueue and dequeue; only the type written in the angle brackets changes
  a PrintJob put on the ticket queue does not compile

Good days and bad days
  with up to 1,000 documents waiting
  enqueue: best 1, average 1.0, worst 1 step
  dequeue: best 1, average 1.0, worst 1 step
  search: best 1, average 500.5, worst 1,000 steps
  space: one node for each document waiting, O(n), and nothing kept in reserve
  already in Java: the java.util.Queue interface; ArrayDeque is the usual class behind it
```

[Back to the project](../README.md)
