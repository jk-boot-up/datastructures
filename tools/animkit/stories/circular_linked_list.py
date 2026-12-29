"""The circular linked list: friends around a table, taking turns."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, generic, side

TITLE = "Circular Linked List"
SUBTITLE = "Friends around a table take turns: the last one points back at the first, so the game never has to start again."
CARDS = dict(Ann=7, Ben=4, Cat=9, Dan=6, Eve=0, Fay=3)


def middle(table):
    return [
        step("Joining and leaving the game", "Eve joins",
             """In the second round, Eve wants to play too, and will be the last of this round. Eve is placed between
             the last player and the first. Eve points at the first player, and Ben, who was last, points at Eve. Two pointers are set, and
             nobody has to move.""",
             table("Cat Dan Ann Ben Eve", {"Eve": "new", "Ben": "hi"}), "one more chair at the end of the round", ["two turns", "Eve joins"]),
        step("Joining and leaving the game", "Ann leaves",
             """Ann has to go home. Dan sits before Ann, so Dan now points at Ben. The circle is closed again. To find
             the player before Ann, the list has to be walked, as in any singly linked list.""",
             table("Cat Dan Ben Eve", {"Dan": "hi"}), "Dan points past Ann", ["Ann leaves"]),
        step("Last one standing", "Every third one is out",
             """Here is an old counting game. Five players stand in a circle, and every third one is out, until a
             single one is left. With a circle this is very simple: go two steps on, take the next one out, and go on
             counting from there. Ben is out first, then Cat, Ann and Dan. Eve wins.""",
             table("Cat Dan Ben Eve Ann", {"Ben": "bad", "Cat": "bad", "Ann": "bad", "Dan": "bad", "Eve": "ok"}, ((0, "count from here"),)), "the winner is Eve", ["five players", "the winner"]),
    ]


def java_middle(v, table):
    """The Java demo lets other people come and go."""
    steps = [
        step("Joining and leaving the game", "Eve joins",
             """Eve wants to play too, and will be the last of the round. Eve is placed between Dan, who was last, and
             Ann, who is first. Eve points at Ann, Dan points at Eve, and the list remembers Eve as its last node. That is
             three pointers, and nobody has to move.""",
             table("Ann Ben Cat Dan Eve", {"Eve": "new", "Dan": "hi"}), "one more chair at the end of the round", ["insertAtEnd(Eve)"]),
        step("Joining and leaving the game", "Fay joins, and Ann leaves",
             """Fay sits down between Ben and Cat, and Ann has to go home. Eve sits before Ann, so Eve now points at Ben. The
             circle is closed again. Finding somebody means asking one player after another, one round at most.""",
             table("Ben Fay Cat Dan Eve", {"Fay": "new", "Eve": "hi"}), "Eve points past Ann", ["Fay sits down", "Ben", "search"]),
    ]
    if v.recursive:
        return steps + [step("Last one standing", "Every third one is out",
             """Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one
             is left. Who is it? A function that calls itself can answer without any list. With one player, it is the
             one in place zero. With one player more, the winner is three places further round the circle. Five calls, and
             the answer is place three. Counted from zero, that is the fourth player.""",
             calls("5 players: place 3", "4 players: place 0", "3 players: place 1", "2 players: place 1", "1 player: place 0"),
             "the fourth player wins")]
    return steps + [step("Last one standing", "Every third one is out",
             """Here is an old counting game. Five players stand in a circle, and every third one is out, until a single one
             is left. With a circle this is very simple: go two steps on, take the next one out, and go on counting from
             there. Cat is out first, then Ann, Eve and Ben. Dan wins.""",
             table("Ann Ben Cat Dan Eve", {"Cat": "bad", "Ann": "bad", "Eve": "bad", "Ben": "bad", "Dan": "ok"}, ((0, "count from here"),)),
             "the winner is Dan")]


def story(v):
    def table(names, marks=None, pointers=((0, "next turn"),), **more):
        names = names.split()
        return dict(type="linked", circular=True, nodes=["%s %d" % (n, CARDS[n]) if v.generic else n for n in names],
                    marks={str(names.index(k)): m for k, m in (marks or {}).items()}, pointers=[list(p) for p in pointers], **more)

    steps = [
        step("After the last player", "After the last player",
             """Four friends play a card game: Ann, Ben, Cat and Dan. After Dan, it is Ann's turn again. A straight
             list ends at Dan, with a pointer to nothing. So at every turn the program must ask whether the list is at
             its end, and jump back to the start.""",
             dict(table("Ann Ben Cat Dan", {"Dan": "bad"}, ()), circular=False), "a straight list ends, but the game goes on"),
        step("Joining the two ends", "Joining the two ends",
             """At a round table there is no end. So let the last node point back at the first. This is a circular linked list. There
             is no null in it anywhere. The list remembers the last node, because the first is just one step behind
             it. That way both ends are close at hand.""",
             table("Ann Ben Cat Dan"), "the last one points at the first", ["a table for one", "(back to Ann"]),
        step("Joining the two ends", "Taking turns",
             """Now a turn is only one step along the circle. Six turns are Ann, Ben, Cat, Dan, and then Ann and Ben
             again. Nothing special happens after Dan, and there is nothing to check.""",
             table("Ann Ben Cat Dan", {"Ann": "hi", "Ben": "hi"}, ((0, "turns 1 and 5"), (1, "turns 2 and 6"))), "each turn moves one pointer", ["six turns"]),
    ]
    steps += java_middle(v, table) if v.lang == "java" else middle(table)
    if v.recursive:
        steps.append(step("How deep the calls go", "Where does it stop?",
                          """A function that walks round the table by calling itself has a problem: there is no null to
                          stop at. So it stops when it has reached the last node of the round. Without that check it
                          would go round for ever. """ + OVERFLOW,
                          calls("Ann", "Ben", "Cat", "Dan is the last: stop"), "one waiting call for each player"))
    if v.generic:
        steps.append(step("One list, any type", "A traffic light",
                          """The same circle can hold anything that goes round. Here it is a traffic light: red, green,
                          yellow, and red again. """ + generic(v),
                          dict(type="linked", circular=True, nodes=["red", "green", "yellow"], marks={"0": "bad", "1": "ok", "2": "hi"}), "the same circle, another type"))
    steps += [
        step("Good days and bad days", "What is quick",
             """What does it cost? The next turn, a new player at either end, and taking the first one away are one step
             in every case: O of one. Only the last player is hard to take away. The whole circle must be walked to
             find the one before, which is O of n.""",
             side(costs("the next turn", "best 1", "average 1", "worst 1"), costs("taking the last one away", "always a whole round"), vertical=True),
             "O(1) for a turn", ["next turn", "delete at the end"]),
        step("Good days and bad days", "What is slow",
             """Searching among one thousand players takes one step at best, five hundred on average, and a thousand at
             worst: O of n. The space is one pointer for each player. """ +
             ("The recursive walks also need one waiting call for each player. " if v.recursive else "") +
             """To sum up: when something goes round and round, let the data go round too. Computers use such circles to
             give each running program its turn. Thanks for watching.""",
             costs("players looked at, among 1,000", "best 1", "average 500.5", "worst 1,000"), "O(n) to search", ["search, and", "space:", "already in"]),
    ]
    return table("Ann Ben Cat Dan"), steps
