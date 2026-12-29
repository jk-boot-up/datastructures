"""The B-tree: a library's card catalogue in drawers."""

from animkit import step
from stories.common import costs, drawers, generic, side

TITLE = "B-Tree"
SUBTITLE = "A library's cards in drawers: walking to a drawer is slow and reading its cards is quick, so each drawer holds many."


def story(v):
    steps = [
        step("A room full of drawers", "Walking is slow, reading is quick",
             """A library has a card for every book, in drawers along the walls. Walking to a drawer takes long. Looking through the cards in
             an open drawer is quick. If each drawer had only one card, as in a search tree, finding one of a thousand cards
             would take ten walks. So put many cards in each drawer. A computer's disk is just like that: slow to reach a
             place, but quick to read all that lies there.""",
             dict(type="array", index=False, cells=["walk to a drawer", "read its cards"], marks={"0": "bad", "1": "ok"}), "many cards for each walk"),
        step("The first drawer", "The first drawer",
             """Our drawers are small, so that we can see what happens. Each has room for three cards. Ten, twenty and thirty lie in the
             first one, in order.""",
             drawers("[10 20 30]", text=24, box_h=54), "room for three cards"),
        step("A full drawer is split", "A full drawer is split",
             """Card forty does not fit. So the drawer is split. The middle card, twenty, goes up into a new drawer. The smaller cards stay
             in one drawer on the left, and the larger ones get another on the right. The top drawer now shows the way: below twenty, go
             left, above twenty, go right.""",
             drawers("([10] 20 [30 40])", {"s20": "hi", "30 40": "new"}, text=22, box_h=48), "the middle card goes up"),
        step("The catalogue grows at the top", "Growing at the top",
             """More cards come, up to one hundred. Again and again a drawer is full, is split, and sends its middle card up. When the
             top drawer is full, it is split too, and there is a new top. So the tree never grows at the bottom. A new row
             appears only at the top, and all the lowest drawers are always equally far away.""",
             drawers("(([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))", {"s40": "hi"}), "all lowest drawers are equally far away"),
        step("Finding a card", "Finding a card",
             """Where is card seventy? It is above forty, so go right. It is between sixty and eighty, so take the drawer in the middle. There it is, after opening three
             drawers. Seventy five would be in the same drawer. It is not there, and below there is nothing, so
             it does not exist.""",
             drawers("(([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))", {"s40": "hi", "s60_80": "hi", "70": "ok"}), "three drawers opened"),
        step("Cards taken out", "Taking cards out",
             """When cards are taken out, a drawer may become empty. Then it borrows a card from its neighbour, or it is joined with
             the neighbour into one. This can go on up to the top, and then a whole row disappears. The tree shrinks just as it has grown, at the top.""",
             drawers("([20 30] 40 [50] 60 [70 100])", {"20 30": "hi", "70 100": "hi"}), "drawers are joined, and one row goes away"),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Books by number",
             """The cards may hold more than a number. Here each key is a book, with a number and a title, ordered by
             the number. """ + generic(v),
             dict(type="array", index=False, cells=["510 Counting", "641 Soups", "790 Chess", "813 Emma"]), "ordered by the book's number"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? With three cards in a drawer, one thousand cards need nine open drawers at worst. With
             ninety nine in a drawer, it is two! About as many cards are compared, but far fewer drawers are opened, and opening is what takes the time. A
             million cards never need more than four. """ +
             ("So the recursive calls are only a few deep. " if v.recursive else "") +
             """Searching, putting in and taking out are O of log n, on average and at worst. The space is O of n. To sum
             up: when reaching a place is slow, take much with you each time. Nearly all databases and file systems are built like this. Thanks
             for watching.""",
             side(costs("drawers opened, 3 cards in each", "best 1", "average 8.0", "worst 9"), costs("drawers opened, 99 cards in each", "best 1", "average 2.0", "worst 2"), vertical=True),
             "O(log n), with very few drawers"))
    return drawers("(([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))"), steps
