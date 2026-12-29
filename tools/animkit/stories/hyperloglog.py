"""HyperLogLog: how many different people visited a website today?"""

from animkit import step
from stories.common import costs, generic, side

TITLE = "HyperLogLog"
SUBTITLE = "Counts millions of different visitors with a few small numbers, like luck with a coin."
FOUR = [2, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0]
ALL = [2, 5, 0, 2, 0, 3, 6, 6, 0, 0, 3, 1, 0, 0, 2, 2]


def story(v):
    def drawers(values, marks=None, title=None):
        p = dict(type="array", cells=values, cell_w=50, marks={str(i): m for i, m in (marks or {}).items()})
        return dict(p, title=title) if title else p

    def tosses(bits, first, title):
        """The bits of one name: the drawer in one colour, and the first one behind it in another."""
        marks = {str(i): "hi" for i in range(4)}
        marks[str(3 + first)] = "ok"
        return dict(type="array", index=False, cells=list(bits), cell_w=42, marks=marks, title=title)

    steps = [
        step("How many people were here?", "How many people were here?",
             """The owner of a website asks: how many different people were here today? Ann comes once, and Ben comes again and again. So it is not enough to count the visits. We could write down all names, and look whether a name is new. But
             with a hundred million people, that is a very long list.""",
             dict(type="array", index=False, cells=["Ann", "Ben", "Cat", "Ben", "Dan", "Ben"], cell_w=76, marks={"1": "hi", "3": "dim", "5": "dim"}), "six visits, but four people"),
        step("Tossing a coin", "Tossing a coin",
             """Here is a surprising idea. Somebody tosses a coin, zero or one, and says: once I had five zeros in a row, before the first one came. That happens only once in thirty-two times. So you know that they have tossed the coin quite often.
             A long row of zeros tells us that there were many tries. And the hash of a name looks just like a row of tosses.""",
             dict(type="array", index=False, cells=[0, 0, 0, 0, 0, 1], marks={str(i): "ok" if i == 5 else "hi" for i in range(6)}), "five zeros in a row are rare"),
        step("Sixteen drawers", "Sixteen drawers",
             """But one single row could be just luck. So we take sixteen drawers, and each keeps one small number. Here is the hash of Ben. The first four bits say which drawer: number seven. In the rest we look for the first one. It is at place
             six. So drawer seven gets a six.""",
             side(tosses("01110000010111", 6, "Ben"), drawers(FOUR[1:0] + [0] * 7 + [6] + [0] * 8, {7: "new"}, "the drawers"), vertical=True), "drawer 7, place 6"),
        step("Sixteen drawers", "Only the largest place stays",
             """Cat belongs to drawer seven too, and has the first one at place three. But there is a six in this drawer already. The drawer only keeps the largest number, so it stays. Dan goes to drawer zero, with a two.""",
             side(tosses("01110010100100", 3, "Cat"), drawers(FOUR, {7: "ok", 0: "new"}, "the drawers"), vertical=True), "3 is less than 6, so nothing changes"),
        step("Coming again", "Coming again",
             """Now Ben comes a hundred times more. His name has the same hash each time. So it is the same drawer, and the same place, and nothing changes. That is just what we need: we count people, not visits.""",
             drawers(FOUR, {7: "ok"}), "the same hash, so the same drawer"),
        step("How many were there?", "How many were there?",
             """Twelve more people come. Now, how many were there? Six of the sixteen drawers are still empty. From that we can tell: it must have been about fifteen people. Really, it was sixteen. When many more people come, no drawer is empty any
             more. Then the numbers in the drawers tell us how many there were.""",
             drawers(ALL, {i: "hi" for i, n in enumerate(ALL) if n == 0}), "six empty drawers: about 15 people", show=["about 15 people"]),
        step("Monday and Tuesday", "Monday and Tuesday",
             """The website counts each day on its own. Sixty thousand people come on Monday, and sixty thousand on Tuesday. But some of them came on both days, so we must not add up. We take each pair of drawers, and keep the larger number. That is
             exactly what the drawers would be, if we had counted both days together.""",
             side(drawers(ALL[:8], None, "Monday"), drawers([1, 5, 3, 0, 2, 4, 3, 6], None, "Tuesday"), drawers([2, 5, 3, 2, 2, 4, 6, 6], {i: "ok" for i in range(8)}, "both days"), vertical=True),
             "the larger number of each pair"),
    ]
    if v.generic:
        steps.append(step("Any element with a hash", "Any element with a hash",
                          """It works for other things too, for example for visitors with a name and a town. Ann from Rome and Ann from Oslo are two people. And Ann from Rome, coming again, is no new one. """ + generic(v),
                          dict(type="array", index=False, cells=["Ann, Rome", "Ann, Oslo", "Ann, Rome"], cell_w=130, marks={"0": "ok", "1": "ok", "2": "dim"}), "two different people", show=["again: 2 people"]))
    steps.append(
        step("Good days and bad days", "What it costs",
             """What does it cost? To note a visitor, we open one drawer. That is O of one, always. To tell how many there were, we look into all M drawers, so that is O of M. The space is O of M too. With one thousand and twenty-four drawers, that
             is one kilobyte, even for a hundred million people. The price is that the number is not exact. On average it was wrong by twenty-eight of a thousand, about three per cent, and never by more than eleven per cent. With four
             times as many drawers, the mistakes are about half as large. To sum up: a little luck, measured in many drawers, can count millions. Thanks for watching.""",
             costs("wrong by so many of 1,000", "best 0", "average 28.2", "worst 105"), "one kilobyte for millions of people"))
    return drawers(ALL), steps
