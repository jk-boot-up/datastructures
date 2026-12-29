# Disjoint Set (Union-Find), explained

**Islands get bridges, and we want to know at once: can I walk from this one to that one?**

This is the story of [the animation](animation.html), to read at your own speed. The boxes show what the demo prints.

## Eight islands

![eight groups of one](images/eight-islands.svg)

*eight groups of one*

Here are eight islands, and there is no bridge yet. So each island is a group of its own. Bridges will be built, one after another, and people will ask again and again: can I walk from this island to that one?

```text
each island is a group of its own: Ash | Bay | Cove | Dale | Elm | Fern | Glen | Hill
```

## The first bridge

![Bay points at Ash](images/the-first-bridge.svg)

*Bay points at Ash*

Ash and Bay get a bridge. Now they are one group. We show that by letting Bay point at Ash. Ash is at the top, and it stands for the whole group.

```text
Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) | Cove | Dale | Elm | Fern | Glen | Hill
Cove and Dale, then Ash and Cove: Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill
only the tops are connected, so for two large groups it is still one step
```

## Two groups become one

![only the tops are connected](images/two-groups-become-one.svg)

*only the tops are connected*

Cove and Dale get a bridge too, with Cove at the top. Then there is a bridge between these two groups. We do not touch every island. Only the top of the one group is put below the top of the other one. That is a single step, even for very large groups.

```text
Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) | Cove | Dale | Elm | Fern | Glen | Hill
Cove and Dale, then Ash and Cove: Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill
only the tops are connected, so for two large groups it is still one step
```

## Can I walk there?

![the same top means the same group](images/can-i-walk-there.svg)

*the same top means the same group*

Can I walk from Bay to Dale? From both, we go up to the top. From Bay we get to Ash, and from Dale over Cove also to Ash. It is the same top, so yes. And from Bay to Elm? Elm is a top of its own, so no.

```text
from Bay to Dale? go up from both: Ash and Ash, so yes
Dale stood below Cove, and now it points straight at Ash: Ash(Bay Cove Dale) | Elm | Fern | Glen | Hill
from Bay to Elm? go up from both: Ash and Elm, so no
```

## The smaller group goes below

![the first rule: small below large](images/the-smaller-group-goes-below.svg)

*the first rule: small below large*

Now there is a bridge from Elm to Bay. Which top goes below the other one? Elm is alone, and the other group has four islands. So Elm goes below Ash. If it were the other way round, four islands would get further away from the top. This way, it is only one.

```text
a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash
Ash(Bay Cove Dale Elm) | Fern | Glen | Hill
so nobody gets further from the top, except those in the smaller group
```

## The longest way

![three steps from Hill to the top](images/the-longest-way.svg)

*three steps from Hill to the top*

The longest ways come up when both groups always have the same size. Here are the same eight islands, joined like that. From Hill to the top it is three steps, over Glen and Elm to Ash. With eight islands, it can never be more than that.

```text
the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill)))
from Hill to the top it is 3 steps, over Glen and Elm to Ash
and now all three point straight at the top: Ash(Bay Cove(Dale) Elm(Fern) Glen Hill)
the next time, it is 1 step
```

## The way gets shorter

![the second rule: point straight at the top](images/the-way-gets-shorter.svg)

*the second rule: point straight at the top*

But we have just walked this way, so now we know the top. Hill, Glen and Elm may all point straight at Ash. We write that down, and the next time it is only one step. So every search makes the later ones quicker.

```text
the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill)))
from Hill to the top it is 3 steps, over Glen and Elm to Ash
and now all three point straight at the top: Ash(Bay Cove(Dale) Elm(Fern) Glen Hill)
the next time, it is 1 step
```

## The search calls itself

![each one asks the one above](images/the-search-calls-itself.svg)

*each one asks the one above*

Here the search calls itself. Hill asks Glen for the top, Glen asks Elm, and Elm asks Ash. Ash is the top, and gives the answer. On the way back, each one writes it down. So the second rule needs no extra loop. With one thousand islands, there were eleven calls at most, so the call stack cannot overflow.

```text
call stack: one call for each step and one for the top, 11 deep at most, so it cannot overflow
```

## Any type of island

![Ash with 3 beaches, Bay with 7](images/any-type-of-island.svg)

*Ash with 3 beaches, Bay with 7*

The elements can be of any type, because the groups only work with their numbers. Here each island has a name and a number of beaches. The C language has no special feature for this. The structure works with pointers that may point at anything, and the program hands over small functions that know how to compare or print one element. The compiler cannot notice a wrong type, so here the programmer has to be careful.

```text
a set of structs: the top of Bay (7 beaches) is Ash (3 beaches)
```

## What it costs

![almost O(1) on average](images/what-it-costs.svg)

*almost O(1) on average*

What does it cost? We joined one thousand and twenty-four islands in the worst possible way. Then each one looked for its top. That took two steps on average, and ten at worst. When they all did it once more, it was one step at most. So over many questions, it is almost O of one, and for a single one at worst it is O of log n. The space is O of n, two numbers for each island. There is one thing it cannot do: take a bridge away again. To sum up: put the small below the large, and remember what you have found.

```text
each island looks for its top: best 0, average 2.0, worst 10 steps up
and once more: best 0, average 1.0, worst 1 steps up
```

## Everything the demo prints

```text
Eight islands without a bridge
  each island is a group of its own: Ash | Bay | Cove | Dale | Elm | Fern | Glen | Hill

Bridges are built
  Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) | Cove | Dale | Elm | Fern | Glen | Hill
  Cove and Dale, then Ash and Cove: Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill
  only the tops are connected, so for two large groups it is still one step

Can I walk there
  from Bay to Dale? go up from both: Ash and Ash, so yes
  Dale stood below Cove, and now it points straight at Ash: Ash(Bay Cove Dale) | Elm | Fern | Glen | Hill
  from Bay to Elm? go up from both: Ash and Elm, so no

The smaller group goes below
  a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash
  Ash(Bay Cove Dale Elm) | Fern | Glen | Hill
  so nobody gets further from the top, except those in the smaller group

The way gets shorter
  the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill)))
  from Hill to the top it is 3 steps, over Glen and Elm to Ash
  and now all three point straight at the top: Ash(Bay Cove(Dale) Elm(Fern) Glen Hill)
  the next time, it is 1 step

Any type of element
  a set of structs: the top of Bay (7 beaches) is Ash (3 beaches)

Good days and bad days
  1,024 islands, always joined in groups of the same size, which is the worst that can happen
  each island looks for its top: best 0, average 2.0, worst 10 steps up
  call stack: one call for each step and one for the top, 11 deep at most, so it cannot overflow
  and once more: best 0, average 1.0, worst 1 steps up
  find_top, connected and join: average almost O(1) over many, worst O(log n) for a single one
  without the two rules, the islands could stand in one long line, and then it would be O(n)
  space: O(n), two numbers for each island
  what it cannot do: take a bridge away again
  already in C: nothing
```

[Back to the project](../README.md)
