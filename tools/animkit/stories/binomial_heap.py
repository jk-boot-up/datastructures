"""The binomial heap: chess clubs that keep their players in tournaments of 1, 2, 4 and 8."""

from animkit import step
from stories.common import calls, costs, family, generic, side

TITLE = "Binomial Heap"
SUBTITLE = "Two chess clubs merge their tournaments, just as two numbers are added."
NORTH = "5 | 1(8) | 2(4(9) 6)"
SOUTH = "10 | 3(7)"


def story(v):
    steps = [
        step("Two winners play", "Two players, one game",
             """A chess club wants to know its best player. Each player has a place in the ranking, and one is the best. Player six plays against player two. Two is better, so two
             wins and goes above. That is a tournament for two.""",
             side(family("6 | 2", {"6": "hi", "2": "hi"}, title="before"), family("2(6)", {"2": "ok"}, title="after")), "the winner goes above"),
        step("Two winners play", "Two winners play",
             """Nine and four play as well, and four wins. Now the two winners play against each other, and two wins again. So one more game makes a tournament for four. Each time, the size
             doubles: one, two, four, eight.""",
             side(family("2(6) | 4(9)", {"2": "hi", "4": "hi"}, title="before"), family("2(4(9) 6)", {"2": "ok", "4": "new"}, title="after")), "one game doubles the size"),
        step("Every number is a sum of these", "Every number is a sum of these",
             """The North club has seven players. Seven is one and two and four, so it has three tournaments of these sizes. The South club has three players, one and two. There are never two
             tournaments of the same size, because those two would play, and become one. The best player of a club is one of the few on top.""",
             side(family(NORTH, {"1": "ok"}, title="North: 1 + 2 + 4 = 7"), family(SOUTH, {"3": "ok"}, title="South: 1 + 2 = 3"), vertical=True), "sizes 1, 2, 4, 8, and each only once"),
        step("Merging is adding", "Merging is adding",
             """Now the two clubs become one. It works like adding two numbers, from the smallest size to the largest. Both clubs have a tournament for one. Five and ten play, and that makes
             a tournament for two. It is carried over to the next size.""",
             side(family("5(10) | 1(8) | 3(7)", {"5": "new", "10": "new"}, title="size 2, three times"), family("2(4(9) 6)", title="size 4"), vertical=True), "1 + 1 = 2, carried over"),
        step("Merging is adding", "Carried over again",
             """Now there are three tournaments for two. One of them stays. The other two play, and that makes one for four. There is one for four already, so these two play as well, and we have one
             for eight. Three games, and the clubs are one, with ten players: two and eight.""",
             family("3(7) | 1(2(4(9) 6) 5(10) 8)", {"1": "ok", "2": "new", "5": "new"}), "2 + 8 = 10 players"),
        step("The best player leaves", "The best player leaves",
             """The best player leaves the club. We compare the ones on top, a three and a one, so it is number one. Below this player are three tournaments, for four, for two and for one. That is a heap
             too!""",
             side(family("3(7)", title="stays"), family("8 | 5(10) | 2(4(9) 6)", {"8": "hi", "5": "hi", "2": "hi"}, title="was below number 1"), vertical=True), "what is left is a heap as well"),
        step("The best player leaves", "And merged again",
             """So we merge it with the rest, in the same way. Eight stays alone. Three and five play, and then two and three. Now there are nine players, one and eight, and number two is the best. It took
             three comparisons in all.""",
             family("8 | 2(3(5(10) 7) 4(9) 6)", {"2": "ok", "3": "new"}), "1 + 8 = 9 players"),
        step("From the best to the last", "From the best to the last",
             """If all of them leave, one after another, they go in the order of the ranking: two, three, four, and so on, up to ten.""",
             dict(type="array", index=False, cells=[2, 3, 4, 5, 6, 7, 8, 9, 10], marks={"0": "ok"}), "always the best one first"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The adding calls itself",
             """Here the adding is written so that it calls itself. Each call takes care of one size, and hands the tournament that is carried over to the next call. There are only
             as many sizes as the number of players has binary digits. For two thousand players that was never more than twelve calls, so the call stack cannot overflow.""",
             calls("size 1, carry 2", "size 2, carry 4", "size 4, carry 8", "size 8"), "one call for each size", show=["12 deep"]))
    if v.generic:
        steps.append(step("Any element with an order", "Whole players in the heap",
             """The heap can hold any type that has an order. Here it holds players with a name and a place. Ben is number ten, Cat twenty, and Ann thirty. So Ben comes
             first. """ + generic(v),
             dict(type="array", index=False, cells=["Ben 10", "Cat 20", "Ann 30"], marks={"0": "ok"}), "ordered by the ranking"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? One thousand players joined, with one comparison each on average, and nine at worst. Two clubs of one thousand became one with six comparisons. When the best one left,
             that took twelve on average, and eighteen at worst. So inserting is O of one on average and O of log n at worst. Merging, seeing the best one and removing it are O of log n, even at
             worst. The space is O of n, with two pointers and a number for each player. To sum up: keep trees of sizes one, two, four and eight, and merging is as easy as adding. Thanks for
             watching.""",
             costs("comparisons when the best one leaves", "best 0", "average 11.8", "worst 18"), "O(log n), even at worst", show=["two clubs of 1,000 become one: 6 comparisons"]))
    return family(NORTH, {"1": "ok"}), steps
