# Stack, explained

**Undo in a text editor: the last edit made is the first one taken back, so edits are kept on a pile.**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Which edit comes back first?

![the newest edit must be undone first](images/which-edit-comes-back-first.svg)

*the newest edit must be undone first*

Somebody writes in a text editor. They type a bracket, type the letter a, make it bold, and type another bracket. The last one was a mistake, so they press undo. Which edit must be taken back? Not the oldest one, but the newest. Undo always works backwards.

```text
edits so far: type ( at 0, type a at 1, bold at 1, type ] at 2
taking the oldest edit first would undo "type ( at 0"
undo has to take back the newest edit first: "type ] at 2"
```

## A pile of edits

![push: put it on top](images/a-pile-of-edits.svg)

*push: put it on top*

So the edits are kept like a pile of plates. A new edit goes on top, and only the top one can be taken. This is a stack. Putting something on top is called push. Inside, it is an array with five places, and one number that says where the top is. A push writes one value and moves the top. That is one step.

```text
an empty stack: top = -1, capacity 5
after 4 pushes: [type ( at 0, type a at 1, bold at 1, type ] at 2 <- top]
top = 3: the index of the newest edit; 1 step for each push
```

## Taking from the top

![pop: take the top one away](images/taking-from-the-top.svg)

*pop: take the top one away*

Undo takes the edit from the top. That is called pop. The wrong bracket is gone, and with a second undo, bold is gone too. Sometimes we only want to look at the top, and leave it where it is. That is called peek. Each of them is one step, because nothing below the top is ever touched.

```text
pop() = type ] at 2: 1 step, top is now 2
peek() = type a at 1: 1 step, and nothing is removed
undo stack: [type ( at 0, type a at 1 <- top]
```

## A second pile

![redo: from one pile to the other](images/a-second-pile.svg)

*redo: from one pile to the other*

And what if the user changes their mind again? Nothing is lost, because each undone edit was put on a second stack. Redo takes bold from the top there, and puts it back here. Two piles are enough for undo and redo.

```text
each undone edit was pushed on a second stack: [type ] at 2, bold at 1 <- top]
redo pops it there and pushes it back here: [type ( at 0, type a at 1, bold at 1 <- top]
```

## Empty and full

![both must be noticed](images/empty-and-full.svg)

*both must be noticed*

Two things can go wrong. When the stack is empty, there is nothing to pop. This is called underflow. When all five places are taken, a push has no room. This is called overflow. The stack must notice both, and say so, instead of reading or writing outside its array.

```text
pop() on an empty stack: underflow: the stack is empty
push() on a full stack: overflow: the stack is full (5 of 5)
```

## Checking brackets

![the last one opened is closed first](images/checking-brackets.svg)

*the last one opened is closed first*

A stack can do more. Are all brackets in a text closed in the right order? Go through the text. Each opening bracket is pushed. At each closing one, the top of the stack must be its partner, and is popped. At the end the stack must be empty. The last bracket opened is the first one to be closed, and that is just what a stack does.

```text
(a[1] + b) balanced: true
(a] balanced: false
((a) balanced: false
a) balanced: false
the last bracket opened must be the first one closed: a stack again
```

## Edits, letters, anything

![written once, used for both](images/edits-letters-anything.svg)

*written once, used for both*

The editor needs a stack of edits, and the bracket checker a stack of letters. The pushing and popping is the same, so the stack is written once, for any type. In Java, the type is written in angle brackets, and the compiler refuses to put anything else in.

```text
the editor used GenericStack<Edit>; the bracket checker used GenericStack<Character>
pushing a String on a GenericStack<Edit> does not compile: the mistake never runs
each char is boxed: the stack holds a reference to a Character object, not the char itself
search(new Edit("bold", 1)) = 1: a different object, but equal, so equals finds it
```

## What it costs

![O(1) at the top](images/what-it-costs.svg)

*O(1) at the top*

What does it cost? Push, pop and peek take one step, in the best, the average and the worst case. That is O of one. Searching for something deep in the pile is O of n, and a stack is not made for that. The space is O of n: one array, as long as the largest number of edits we allow. To sum up: last in, first out. You find stacks wherever something must go back the way it came, from undo to the calls of a running program.

```text
push: best 1, average 1.0, worst 1 step
pop: best 1, average 1.0, worst 1 step
search: best 1, average 500.5, worst 1,000 steps; a stack is not made for searching
space: one array of the capacity, O(n), whether the stack is full or empty
already in Java: java.util.ArrayDeque, with push, pop and peek
```

## Everything the demo prints

```text
An editor that undoes the wrong thing
  edits so far: type ( at 0, type a at 1, bold at 1, type ] at 2
  taking the oldest edit first would undo "type ( at 0"
  undo has to take back the newest edit first: "type ] at 2"

Keeping the edits on a stack
  an empty stack: top = -1, capacity 5
  after 4 pushes: [type ( at 0, type a at 1, bold at 1, type ] at 2 <- top]
  top = 3: the index of the newest edit; 1 step for each push

Undo, and undo again
  pop() = type ] at 2: 1 step, top is now 2
  peek() = type a at 1: 1 step, and nothing is removed
  undo stack: [type ( at 0, type a at 1 <- top]

Changing your mind: redo
  each undone edit was pushed on a second stack: [type ] at 2, bold at 1 <- top]
  redo pops it there and pushes it back here: [type ( at 0, type a at 1, bold at 1 <- top]

Nothing left to undo, and no room for more
  pop() on an empty stack: underflow: the stack is empty
  push() on a full stack: overflow: the stack is full (5 of 5)

Are the brackets in the document right?
  (a[1] + b) balanced: true
  (a] balanced: false
  ((a) balanced: false
  a) balanced: false
  the last bracket opened must be the first one closed: a stack again

One stack, any type
  the editor used GenericStack<Edit>; the bracket checker used GenericStack<Character>
  pushing a String on a GenericStack<Edit> does not compile: the mistake never runs
  each char is boxed: the stack holds a reference to a Character object, not the char itself
  search(new Edit("bold", 1)) = 1: a different object, but equal, so equals finds it

Good days and bad days
  with up to 1,000 edits on the stack
  push: best 1, average 1.0, worst 1 step
  pop: best 1, average 1.0, worst 1 step
  search: best 1, average 500.5, worst 1,000 steps; a stack is not made for searching
  space: one array of the capacity, O(n), whether the stack is full or empty
  already in Java: java.util.ArrayDeque, with push, pop and peek
```

[Back to the project](../README.md)
