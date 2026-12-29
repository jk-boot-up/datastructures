"""The pairing heap: a help desk that does as little as possible until a request is answered."""

from animkit import step
from stories.common import OVERFLOW, calls, costs, family, generic, side

TITLE = "Pairing Heap"
SUBTITLE = "A help desk: a new request takes one comparison, and the tidying up waits until one is answered."


def story(v):
    steps = [
        step("A help desk on a busy day", "Do as little as possible",
             """A help desk gets requests all day. Each one has some minutes left until it must be answered, and the one with the fewest minutes is next. Requests pour in, so taking one in must be
             quick. The idea is a little lazy: do as little as possible now, and tidy up only when a request is answered.""",
             dict(type="array", index=False, cells=["5 min", "8 min", "3 min", "9 min", "6 min", "7 min"], marks={"2": "ok"}, title="requests, as they come in"), "which one is next?"),
        step("A new request is one comparison", "A new request goes above",
             """There are two requests, with five and eight minutes. The five is on top, and the eight hangs below it. Now one with three minutes comes in. It is compared with the top
             only. Three is less than five, so the three goes above, and everything else hangs below it.""",
             side(family("5(8)", {"5": "hi"}, title="before"), family("3(5(8))", {"3": "new"}, title="after")), "one comparison"),
        step("A new request is one comparison", "Or it goes below",
             """Three more come in: nine, six and seven. Each is compared with the top, and each is larger than three. So each is hung below the three. There is no order between them yet. A
             node may have as many nodes below it as it likes.""",
             family("3(7 6 9 5(8))", {"3": "ok", "7": "new", "6": "new", "9": "new"}), "one comparison each"),
        step("Two desks become one", "Two desks become one",
             """A second desk closes, and its requests move here. The two tops are compared, a three and a four. The four is larger, so it is hung below the three, with all that belongs to it. One
             comparison, and the two heaps are one. It would be just as quick with a million requests.""",
             family("3(4(10) 7 6 9 5(8))", {"3": "ok", "4": "new", "10": "new"}), "one comparison again"),
        step("The first one leaves a row", "The first one leaves a row",
             """Now a request is answered: the three. What is left is a row of five nodes, and nobody knows which one is the smallest. This is where the work is done that
             was put off before.""",
             family("4(10) | 7 | 6 | 9 | 5(8)", {k: "hi" for k in "47695"}), "five nodes without a top"),
        step("The first one leaves a row", "First in pairs",
             """First, they are joined in pairs, from left to right. Four with seven, and the seven goes below. Six with nine, and the nine goes below. The five stays alone. That is what
             gave the pairing heap its name.""",
             family("4(7 10) | 6(9) | 5(8)", {"4": "hi", "6": "hi", "5": "hi", "7": "new", "9": "new"}), "two comparisons"),
        step("The first one leaves a row", "Then all together",
             """Then the pairs are joined, from the last one to the first. The five and the six: the six goes below. Then the four and the five: the five goes below. The four is on top. It took four
             comparisons in all. And the row below the top is shorter now: three nodes instead of five.""",
             family("4(5(6(9) 8) 7 10)", {"4": "ok", "5": "hi", "6": "hi"}), "two more comparisons, and a shorter row"),
        step("Answered one after another", "One after another",
             """The others are answered in the right order: four, five, six, seven, eight, nine, ten.""",
             dict(type="array", index=False, cells=[4, 5, 6, 7, 8, 9, 10], marks={"0": "ok"}), "always the smallest first"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The joining calls itself",
             """Here the joining is written so that it calls itself. It joins the first two nodes, and leaves the rest of the row to the next call. So there is one call for each pair, and for the first
             answer after one thousand requests, that was three hundred and thirty-nine calls. """ + OVERFLOW.replace("With a million elements it is full", "With a row of one million it is full"),
             calls("4 and 7, then the rest", "6 and 9, then the rest", "5 alone"), "one call for each pair", show=["339 deep"]))
    if v.generic:
        steps.append(step("Any element with an order", "Whole requests in the heap",
             """The heap can hold any type that has an order. Here it holds requests with a name and the minutes that are left. Ben has five minutes, Cat ten, and Ann twenty. So Ben is
             answered first. """ + generic(v),
             dict(type="array", index=False, cells=["Ben 5", "Cat 10", "Ann 20"], marks={"0": "ok"}, title="answered"), "ordered by the minutes"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Taking in a request, seeing the first one, and merging two heaps are O of one, always. Answering is where the work is. After one thousand requests, the first
             answer took six hundred and seventy-eight comparisons. But then the row was short, and over all one thousand answers it was eleven on average. So removing is O of log n on
             average, and O of n for a single one at worst. The space is O of n, two pointers for each request. To sum up: be quick when things come in, and tidy up only
             when you have to. Thanks for watching.""",
             costs("comparisons for one answer", "best 0", "average 11.0", "worst 678"), "O(1) to take in, O(log n) on average to answer"))
    return family("3(7 6 9 5(8))", {"3": "ok"}), steps
