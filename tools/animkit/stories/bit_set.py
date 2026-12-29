"""The bit set: which seats in a cinema row are booked?"""

from animkit import step
from stories.common import costs, side

TITLE = "Bit Set"
SUBTITLE = "One bit for each seat in a cinema, and 64 seats in a single step."
AFTERNOON, EVENING = {0, 2, 3, 4, 5, 8}, {1, 6, 7}


def story(v):
    def row(on, marks=None, title=None):
        """The row of seats, 1 where a seat is in the set."""
        p = dict(type="array", cells=[1 if i in on else 0 for i in range(16)], cell_w=44, marks={str(i): m for i, m in (marks or {}).items()})
        return dict(p, title=title) if title else p

    def all_of(seats, how):
        return {i: how for i in seats}

    free = set(range(16)) - AFTERNOON
    moved = {i - 1 for i in free if i > 0}
    steps = [
        step("A row in a cinema", "A row in a cinema",
             """A row in a cinema has sixteen seats, from zero to fifteen. Each seat is booked, or it is free. That is a yes or a no, so one bit is enough for it. The whole row is just one number in the computer, with one bit for each seat. All
             of them are zero, so nobody has booked yet.""",
             row(set()), "16 seats, 16 bits, one number"),
        step("Booking a seat", "Booking a seat",
             """Somebody books seat three. We turn bit three on, and that is all. Some more people come, and take the seats zero, two, four, five and eight. Is seat four taken? We look at bit four, and it is on. So yes. Seat seven is off, so it is
             free.""",
             row(AFTERNOON, all_of(AFTERNOON, "hi")), "a one is a booked seat"),
        step("Two seats side by side", "Two seats side by side",
             """Ann and Ben want to sit together. Seat one is free, but its neighbours are not. Do we have to look at each seat? There is a nice trick. First we turn all bits around, so that a one is a free seat.""",
             side(row(AFTERNOON, None, "booked"), row(free, all_of(free, "ok"), "free"), vertical=True), "all bits turned around"),
        step("Two seats side by side", "Everybody looks at the neighbour",
             """Then we move a copy of all bits one place to the left. Now each seat sees its neighbour right below it. Where both have a one, two seats side by side are free. The first such place is six. So Ann and Ben get the seats six and
             seven. And all sixteen seats were done in the same few steps.""",
             side(row(free, all_of(free & moved, "ok"), "free"), row(moved, all_of(free & moved, "ok"), "the neighbour is free"), vertical=True), "seats 6 and 7"),
        step("The same seat twice", "The same seat twice",
             """Cat comes twice, in the afternoon and in the evening, and wants the same seat both times. We put both rows together: a seat is on, when it is booked in the afternoon, or in the evening, or in both. The computer does this for all
             seats in one single step. The first seat that is still off is number nine.""",
             side(row(AFTERNOON, None, "afternoon"), row(EVENING, None, "evening"), row(AFTERNOON | EVENING, {9: "ok"}, "one of them, or both"), vertical=True), "seat 9 is free both times"),
        step("How many are booked?", "How many are booked?",
             """How many seats are booked? We turn off the last bit that is on, again and again, until none is left. That takes six times, so six seats are booked. The seats that are free cost us nothing.""",
             row(AFTERNOON, all_of(AFTERNOON, "hi")), "six bits are on"),
        step("Good days and bad days", "What it costs",
             """What does it cost? To book a seat, or to ask for one, is always O of one. The bits are packed into numbers of sixty-four bits. So a million seats take only fifteen thousand six hundred and twenty-five of them, and two such halls are put
             together in that many steps. To find the next free seat is O of one at best, when it is near. At worst, it is O of N, but divided by sixty-four, because a full number is skipped at once. In our hall, only each ten thousandth seat is free, and that took eighty-seven looks on average. The space is one bit for each number that could be in the
             set, even when it is not. So for a few very large numbers it is a bad choice. To sum up: when the answer is only yes or no, pack the bits. Thanks for watching.""",
             costs("looks for the next free seat of a million", "best 16", "average 86.8", "worst 157"), "64 seats in one step", show=["15,625|15625"]),
    ]
    return row(AFTERNOON, all_of(AFTERNOON, "hi")), steps
