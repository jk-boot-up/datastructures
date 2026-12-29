"""The B+ tree: a bank's payments, from this day to that day."""

from animkit import step
from stories.common import costs, drawers, generic, side

TITLE = "B+ Tree"
SUBTITLE = "A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one."
BIG = "(([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70]))"


def story(v):
    steps = [
        step("Everything from this day to that day", "From this day to that day",
             """A bank keeps every payment under its day of the year. People rarely ask for one payment. They ask for all payments
             between two days. So two things must be quick: finding the first one, and going on to the next, and the
             next.""",
             dict(type="array", index=False, cells=[12, 20, 33, 36, 41, 48, 54, 64, 70], marks={str(i): "ok" for i in range(2, 7)}), "all payments between two days"),
        step("Pages, and signposts to pages", "A page is split",
             """Payments are kept on pages, and ours have room for three. Day five, twelve and twenty fill the first page. Then day
             thirty three does not fit, and the page is split. A twelve is put above the two pages. But it is only a signpost: before twelve go
             left, from twelve on go right. The payment of day twelve itself is still below, with all the others. This is
             the difference to a plain B-tree.""",
             drawers("([5] 12 [12 20 33])", {"s12": "hi"}, chain=True, text=22, box_h=48), "signposts above, payments below"),
        step("More payments", "All payments in the lowest row",
             """With more payments there are more pages, and more signposts above them. Every payment is in the lowest row. And each page there
             points to the page after it. In the picture, these are the arrows at the bottom.""",
             drawers(BIG, chain=True), "each page points to the next"),
        step("One day", "One day",
             """What was paid on day forty one? Follow the signposts. From thirty six on, go right. From forty one, and before
             forty eight, take this page. There it is: a train ticket, after opening three pages, one in each row. Day forty two leads to the
             same page, but nothing is there for it.""",
             drawers(BIG, {"s20_36": "hi", "s41_48_54": "hi", "41": "ok"}, chain=True), "three pages, one in each row"),
        step("From day 30 to day 60", "Now read on",
             """And now the question for which this tree is made. All payments from day thirty to day sixty. Find the page where day thirty would be. That
             takes three pages. Then just read on, from page to page, along the arrows, until a day is larger than sixty. We never have to
             go up again.""",
             drawers(BIG, {"s20_36": "hi", "s20": "hi", "s33": "hi", "33": "ok", "36": "ok", "41": "ok", "48": "ok", "54 64 70": "ok"}, chain=True), "find the first, then follow the arrows"),
        step("A payment taken back", "A payment taken back",
             """When payments are taken back, pages with too little on them are joined with a neighbour. Look at the signpost thirty six. The payment of that day is
             gone, but the signpost may stay. It still points the right way, and it never said that there is a
             payment.""",
             drawers("(([5] 12 [12]) 20 ([20] 33 [33] 36 [54] 64 [64 70]))", {"s33_36_64": "hi"}, chain=True), "a signpost may outlive its payment"),
    ]
    if v.generic:
        steps.append(step("Any key with an order, and any value", "Any key, any value",
             """The key can be a real date, with a month and a day, and the value can be anything, such as the amount. How much was paid in
             March? That is again a question from one day to another. """ + generic(v),
             dict(type="array", index=False, cells=["from 1 March", "to 31 March", "760 in total"], marks={"2": "ok"}), "a date as the key, an amount as the value"))
    steps += [
        step("Good days and bad days", "Finding one payment",
             """What does it cost? With up to ninety nine payments on a page, any of one thousand payments is found with two
             pages, always. The payments are all in the lowest row, so the best, the average and the worst case are nearly
             the same: O of log n.""",
             costs("pages opened, among 1,000 payments", "best 2", "average 2.0", "worst 2"), "O(log n), always", ["99 on a page", "get, put"]),
        step("Good days and bad days", "Reading many in a row",
             """The great strength is reading in order. Two hundred payments in a row need six pages. Finding each one separately would open four
             hundred. For a range of m payments, that is O of log n plus m. The space is O of n, and a few signposts. To sum up: signposts above, everything
             below, and a way from each page to the next. Most databases keep their tables like this. Thanks for watching.""",
             side(costs("reading on", "best 6 pages"), costs("one by one", "worst 400 pages")), "6 pages instead of 400", ["200 in a row", "a range", "space", "already in"]),
    ]
    return drawers(BIG, chain=True), steps
